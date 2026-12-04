/*
 * aplicacion.cpp
 *
 *  Created on: 7 ago. 2025
 *      Author: Gabriel
 */




#include "main.h"
#include "inicializacion.h"


#define TIEMPO_ENTRE_PASOS 3
#define TIEMPO_DE_PAUSA 35
#define TIEMPO_DE_APAGADO 5


#define DEBUG 1

static bool subiendo = true;

static uint8_t ciclos = 0;

void incremento(void){

	subiendo = (digiPot.getPosicion() < 99);
	if(subiendo){
		digiPot.mover(1, true);
		//digiPot.entrarEnStandby(X9CSeries::ModoStandby::SinGuardar);

#ifdef DEBUG
		emitPos();
#endif

		tmr_inc.TimerStart(TIEMPO_ENTRE_PASOS, incremento, Timer::DEC);
	}
	else{
		tmr_inc.TimerStop();
		//<! en esta condicion el flag "subiendo" es falso
		tmr_dec.TimerStart(TIEMPO_ENTRE_PASOS, decremento, Timer::DEC);
	}
}

void decremento(void){
	subiendo = (digiPot.getPosicion() > 0);
	if(subiendo){
		digiPot.mover(1, false);

#ifdef DEBUG
		emitPos();
#endif

		tmr_dec.TimerStart(TIEMPO_ENTRE_PASOS, decremento, Timer::DEC);
	}
	else{
		tmr_dec.TimerStop();
		digiPot.entrarEnStandby(X9CSeries::ModoStandby::ConGuardar);

		// un pequeño tiempo antes de apagar el digipot para guardar
		tmr_poff.TimerStart(TIEMPO_DE_APAGADO, apagado, Timer::DEC);
	}
}


void apagado(void) {
	potPower.clr();
	tmr_ps.TimerStart(TIEMPO_DE_PAUSA, pausa, Timer::DEC);
}


void pausa(void){

	potPower.set();
	digiPot.enable();
	ciclos++;

#ifdef DEBUG
	emitCiclos();
#endif

	tmr_inc.TimerStart(TIEMPO_ENTRE_PASOS, incremento, Timer::DEC);

}

void emitPos(){
	char buf[10];
	serial.Transmit("posicion: ");
	itoa_simple((int)digiPot.getPosicion(), buf, 10);
	serial.Transmit(buf);
	serial.Transmit("\r\n");
}

void emitCiclos(){
	char buf[10];
	serial.Transmit("Ciclos: ");
	itoa_simple(ciclos, buf, 10);
	serial.Transmit(buf);
	serial.Transmit("\r\n");
}

uint8_t myAtoi( const char* s){
	int val = 0;
	while(*s >= '0' && *s <= '9'){
		val = val * 10 + (*s - '0');
		s++;
	}
	return (uint8_t)val;
}

/**
 * \fn      itoa_simple(int value, char* buffer, int base)
 * \brief   Convierte un entero a string (bases 2–16). Sin uso de heap ni stdlib.
 */
void itoa_simple(int value, char* buffer, int base = 10) {
    if (base < 2 || base > 16) {
        buffer[0] = '\0';
        return;
    }

    char* ptr = buffer;
    bool negativo = (value < 0);
    unsigned int n = negativo ? -value : value;

    // Convertir a string en orden inverso
    do {
        int digit = n % base;
        *ptr++ = (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
        n /= base;
    } while (n > 0);

    if (negativo) *ptr++ = '-';
    *ptr = '\0';

    // Invertir el string
    for (char *p1 = buffer, *p2 = ptr - 1; p1 < p2; ++p1, --p2) {
        char tmp = *p1;
        *p1 = *p2;
        *p2 = tmp;
    }
}


/**
 * \fn      strlen_simple(const char* str)
 * \brief   Devuelve la longitud de una cadena terminada en '\0'.
 * \return  Cantidad de caracteres sin contar el terminador nulo.
 */
size_t strlen_simple(const char* str) {
    size_t len = 0;
    while (str && *str++) len++;
    return len;
}

