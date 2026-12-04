/*
 * X9CSeries.h
 *
 *  Created on: 6 nov. 2025
 *      Author: joe
 */

#ifndef X9CSERIES_H_
#define X9CSERIES_H_

#include "tipos.h"
#include "PerifericoTemporizado.h"
#include "DigitalOutputs.h"

namespace util{
	template<typename T>
	constexpr T absVal(T x){
		return (x < 0)? -x: x;
	}
}


/**
	\class   X9CSeries
	\brief   Manejo no bloqueante de potenciómetros digitales X9C10x (1k,10k,50k,100k)
	\author  Cruz Joe (jocruz@frba.utn.edu.ar)
	\date    2025.11.05
*/
class X9CSeries : public PerifericoTemporizado {
public:
	/**
		\enum pinIndex
		\brief Define los indices para el vector de pines.
	*/
	enum pinIndex {CS = 0, INC, UD };

	/**
		\enum Modelo
		\brief Define los modelos disponibles según resistencia total nominal.
	*/
	enum class Modelo {
		X9C102 = 1000,     /**< 1 kΩ  */
		X9C103 = 10000,    /**< 10 kΩ */
		X9C503 = 50000,    /**< 50 kΩ */
		X9C104 = 100000    /**< 100 kΩ */
	};

	/**
		\enum ModoStandby
		\brief Determina si el dispositivo guarda o no la posición del wiper al entrar en standby.
	*/
	enum class ModoStandby {
		ConGuardar,      /**< Guarda la posición del wiper en la memoria no volátil. */
		SinGuardar       /**< Solo entra en standby, sin guardar en memoria. */
	};

	/**
		\enum Estado
		\brief Representa los estados internos de la máquina de estados del periférico.
	*/
	enum class Estado {
		IDLE,                 /**< Estado inactivo, esperando órdenes. */
		MOVER,                /**< Se están generando pulsos de movimiento. */
		GUARDAR,              /**< Se está guardando la posición en memoria. */
		STANDBY,              /**< Standby posterior a operación. */
		STANDBY_SIN_GUARDAR   /**< Entrando a standby sin escritura. */
	};

private:
	DigitalOutputs* pines[3];  			/**< Vector de punteros a salidas digitales: [CS, INC, U/D] */
	Modelo modelo;                      /**< Modelo de potenciómetro. */
	Estado estado;                      /**< Estado actual de la máquina de estados. */
	uint8_t posActual;                  /**< Posición actual del wiper (0–99). */
	const uint8_t maxPos = 99;          /**< Cantidad máxima de pasos posibles. */
	uint16_t resistenciaPaso;           /**< Resistencia equivalente por paso (Rtotal / 99). */
	bool direccionUp;                   /**< Dirección actual de movimiento (true = incrementar). */
	uint8_t pasosPendientes;            /**< Cantidad de pasos restantes por mover. */
	uint16_t temporizador;              /**< Temporizador interno para esperas no bloqueantes. */

public:

	/**
		\fn      X9CSeries(std::vector<digitalOutput*>& salidas, Modelo mod)
		\brief   Constructor: inicializa la clase y registra el callback en la lista del SysTick.
		\param   cs		Puntero al DigitalOutputs CS [CS, INC, U/D].
		\param   inc		Puntero al DigitalOutputs INC [CS, INC, U/D].
		\param   ud		Puntero al DigitalOutputs U/D [CS, INC, U/D].
		\param   mod    Modelo del potenciómetro (X9C102, X9C103, etc.).
	*/
	X9CSeries(DigitalOutputs* cs, DigitalOutputs* inc, DigitalOutputs* ud, Modelo mod);

	void enable();

	/**
		\fn      mover(uint8_t pasos, bool up)
		\brief   Inicia el movimiento del wiper en la dirección indicada.
		\param   pasos  Cantidad de pasos a mover (1–99).
		\param   up     true para incrementar, false para decrementar.
	*/
	void mover(uint8_t pasos, bool up);
	
	/**
		\fn      setPosicion(uint8_t nuevaPos) 
		\brief   Mueve el wiper a una posicion absoluta.
		\param   nuevaPos  Nueva posición absoluta (0-99).
	*/
	void setPosicion(uint8_t nuevaPos);

	/**
		\fn      entrarEnStandby(ModoStandby modo)
		\brief   Lleva al potenciómetro al modo standby, con o sin guardar la posición actual.
		\param   modo   Indica si se debe guardar (ConGuardar) o no (SinGuardar).
	*/
	void entrarEnStandby(ModoStandby modo);

	/**
		\fn      handlerDelPeriferico()
		\brief   Rutina periódica llamada cada 1 ms por el SysTick.
		          Implementa la máquina de estados no bloqueante.
	*/
	void handlerDelPeriferico() override;

	/**
		\fn      getResistencia()
		\brief   Devuelve la resistencia equivalente actual entre VH y VW.
		\return  Resistencia en ohms calculada según la posición del wiper.
	*/
	uint16_t getResistencia() const { return posActual * resistenciaPaso; }

	/**
		\fn      getPosicion()
		\brief   Devuelve la posición actual del wiper.
		\return  Posición del wiper (0-99).
	*/
	uint8_t getPosicion() const { return posActual; }
	
	/**
		\fn      forzarCero()
		\brief   mueve el wiper hacia la posicion mínima (0) enviando multiples pulsos descendentes.
				Se utiliza para sicronizar la posicion logica con el extermo físico cuando se desconoce
				el valor almacenado en la memoria no volatil al encerder al sistema
	 */
	void forzarCero();
	private:
		void setCS(bool v)  { v ? pines[CS]->set() : pines[CS]->clr(); }
		void setINC(bool v) { v ? pines[INC]->set() : pines[INC]->clr(); }
		void setUD(bool v)  { v ? pines[UD]->set() : pines[UD]->clr(); }
};

#endif /* X9CSERIES_H_ */
