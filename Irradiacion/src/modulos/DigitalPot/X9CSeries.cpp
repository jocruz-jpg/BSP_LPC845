/*
 * X9CSeries.cpp
 *
 *  Created on: 6 nov. 2025
 *      Author: joe
 */

#include <DigitalPot/X9CSeries.h>


X9CSeries::X9CSeries(DigitalOutputs* cs, DigitalOutputs* inc, DigitalOutputs* ud, Modelo mod)
	: pines{cs, inc, ud}, modelo(mod), estado(Estado::IDLE), posActual(0),
	  direccionUp(true), pasosPendientes(0), temporizador(0)
{
	setCS(false);
	setUD(direccionUp);
	setINC(true);

	resistenciaPaso = static_cast<uint16_t>(static_cast<uint32_t>(mod) / 99);
	pushCallback();  // registra el callback en el sistema de periféricos temporizados
}

/**
 *	@fn      mover
 *	@brief   Inicia el movimiento del wiper en la dirección indicada.
 */
void X9CSeries::mover(uint8_t pasos, bool up) {
	if (estado != Estado::IDLE) return;  // Evita colisiones de comandos

	if (pasos == 0) return;
	if (pasos > maxPos) pasos = maxPos;

	pasosPendientes = pasos;
	direccionUp = up;
	estado = Estado::MOVER;

	enable();

}

void X9CSeries::enable() {
	setUD(direccionUp);            // Fija dirección
	setINC(true);         // INC alto (estado inactivo)
	setCS(false);         // Habilita el dispositivo
}

/**
	\fn      setPosicion
	\brief   Mueve el wiper a una posicion absoluta.
*/
void X9CSeries::setPosicion(uint8_t nuevaPos) {
    if (nuevaPos > maxPos) nuevaPos = maxPos;
    int delta = (int)nuevaPos - (int)posActual;
    mover(util::absVal(delta), delta > 0);
}

/**
	\fn      entrarEnStandby
	\brief   Lleva al potenciómetro al modo standby, con o sin guardar.
*/
void X9CSeries::entrarEnStandby(ModoStandby modo) {
	if (estado != Estado::IDLE) return;

	if (modo == ModoStandby::ConGuardar) {
		setINC(true);     // INC debe estar HIGH para guardar
		estado = Estado::GUARDAR;
	} else {
		setINC(false);    // INC LOW evita la escritura
		estado = Estado::STANDBY_SIN_GUARDAR;
	}

	// Asegurar flanco válido: primero CS a LOW
	setCS(false);
	//setCS(true);          // Flanco ascendente de CS → standby o escritura
	temporizador = 1;    //  Espera un tick para dar tiempo al flanco
}


void X9CSeries::forzarCero(){
	if(estado != Estado::IDLE) return;
	mover(101, false);
}

/**
	\fn      handlerDelPeriferico
	\brief   Máquina de estados no bloqueante ejecutada cada 1 ms.
*/
void X9CSeries::handlerDelPeriferico() {
	switch (estado) {

	case Estado::IDLE:
		// No hace nada hasta que se solicite una acción
		break;

	case Estado::MOVER:
		if (pasosPendientes > 0) {
			// Generar un pulso de INC ↓↑
			setINC(false);       // flanco descendente -> mueve el wiper
			pasosPendientes--;
			if (direccionUp && posActual < maxPos) {
				posActual++;
			}
			else if (!direccionUp && posActual > 0) {
				posActual--;
			}

			// Pasar al siguiente estado para liberar el tiempo entre pulsos
			temporizador = 1;    // Espera mínima tIL = 1 µs ≈ 1 tick
			estado = Estado::STANDBY_SIN_GUARDAR;
		} else {
			// Ya se movieron todos los pasos
			setCS(true);          // CS↑ → standby sin guardar
			temporizador = 20;    // Esperar tCPH
			estado = Estado::STANDBY;
		}
		break;

	case Estado::STANDBY_SIN_GUARDAR:
		if (temporizador > 0) temporizador--;
		else {
			//setINC(true);
			if (pasosPendientes > 0) {
				// Termina la pausa mínima, INC vuelve a HIGH
				setINC(true);
				estado = Estado::MOVER;  // siguiente paso
			} else {
				// Si ya no hay pasos, se eleva CS y se entra a standby
				setCS(true);
				temporizador = 20;
				estado = Estado::STANDBY;
			}
		}
		break;

	case Estado::GUARDAR:
		if (temporizador > 0) temporizador--;
		else {
			setCS(true);          // CS↑ con INC=HIGH → guarda posición
			temporizador = 20;    // Espera tCPH
			estado = Estado::STANDBY;
		}
		break;

	case Estado::STANDBY:
		if (temporizador > 0) temporizador--;
		else {
			// anti encendido
			setINC(true);
			setUD(true);
			// Se completó el tiempo de standby
			estado = Estado::IDLE;
		}
		break;
	}
}
