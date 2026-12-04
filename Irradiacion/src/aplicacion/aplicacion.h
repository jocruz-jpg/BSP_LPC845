/*
 * aplicacion.h
 *
 *  Created on: 7 ago. 2025
 *      Author: Gabriel
 */

#ifndef APLICACION_H_
#define APLICACION_H_

void incremento(void);
void decremento(void);
void apagado (void);
void pausa (void);

void emitCiclos();
void emitPos();


void uSwitch(void);
void isp(void);
uint8_t myAtoi( const char* s);
void itoa_simple(int value, char* buffer, int base) ;
size_t strlen_simple(const char* str) ;
#endif /* APLICACION_H_ */
