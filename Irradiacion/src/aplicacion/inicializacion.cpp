/*
 * inicializacion.cpp
 *
 *  Created on: 7 ago. 2025
 *      Author: Gabriel
 */

#include "main.h"

#define TIEMPO_ENTRE_PASOS 5
#define TIEMPO_DE_PAUSA 35
#define TIEMPO_DE_APAGADO 5


/*
 * En linux es necesario otorgar permisos al puerto, para ello, luego de conectar el MCU
 * se debe escribir el comando en una terminal:
 * sudo chmod 666 /dev/ttyACM0
 *
 * ttyACM0 es el nuevo puerto, para verificar escribir el comando:
 * ls /dev/tty*
 * antes y después de conectar el LPC para verificar
 */
Uart serial	// salida a RS232 - terminal MCUXpresso
(
					0,
					0 , 				// PortTx
		            25, 				// Pin Tx
					0 ,					// PortRx
					24, 				// Pin Rx
					9600 ,				// baudios
					Uart::ocho_bits ,	// bits de datos
					Uart::NoParidad ,	// tipo de paridad
					64,					// tamaño de buffer de Rx
					64*8 );				// tamaño de buffer de Tx

Timer tmr_inc (incremento, Timer::DEC);
Timer tmr_dec(decremento, Timer::DEC);
Timer tmr_ps(pausa, Timer::DEC);
Timer tmr_poff(apagado, Timer::DEC);



// ------------- Def de digipot -----
DigitalOutputs CS(Gpio::PORT0, 16, Gpio::PUSHPULL, Gpio::HIGH, Gpio::OFF);
DigitalOutputs INC(Gpio::PORT0, 17, Gpio::PUSHPULL, Gpio::HIGH, Gpio::OFF);
DigitalOutputs UD(Gpio::PORT0, 18,  Gpio::PUSHPULL, Gpio::HIGH, Gpio::OFF);


X9CSeries digiPot(&CS, &INC, &UD, X9CSeries::Modelo::X9C103);

DigitalOutputs potPower(Gpio::PORT0, 14,  Gpio::PUSHPULL, Gpio::HIGH, Gpio::OFF);

void inicializacion(void){

	inicOScilador();
	SysTick_InstalarCallback(MiFuncionSysTickCallback);
	Inicializar_SysTick(FREQ_SYSTICK);

	potPower.set();
	digiPot.setPosicion(99);
	//	digiPot.forzarCero();

	for(int i = 0;i <255*16; i++);
	digiPot.setPosicion(0);
	tmr_inc.TimerStart(TIEMPO_ENTRE_PASOS, incremento, Timer::SEG);

}
