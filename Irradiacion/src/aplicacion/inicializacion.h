/*
 * inicializacion.h
 *
 *  Created on: 7 ago. 2025
 *      Author: Gabriel
 */

#ifndef INICIALIZACION_H_
#define INICIALIZACION_H_
#include "X9CSeries.h"
#include "Timer.h"
#include "Uart.h"
#include "DigitalOutputs.h"

extern X9CSeries digiPot;

extern Timer tmr_inc;
extern Timer tmr_dec;
extern Timer tmr_ps;
extern Timer tmr_poff;

extern Uart serial;
extern DigitalOutputs potPower;

void inicializacion(void);



#endif /* INICIALIZACION_H_ */
