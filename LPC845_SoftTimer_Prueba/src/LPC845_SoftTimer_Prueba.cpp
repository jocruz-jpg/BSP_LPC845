/*
 * Copyright 2022 NXP
 * NXP confidential.
 * This software is owned or controlled by NXP and may only be used strictly
 * in accordance with the applicable license terms.  By expressly accepting
 * such terms or by downloading, installing, activating and/or otherwise using
 * the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to
 * be bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software.
 */

#include <cr_section_macros.h>

// TODO: insert other include files here
#include "LPC845Library.hpp"
#include "Interfaces.hpp"
// TODO: insert other definitions and declarations here

using namespace lpc845;
Gpio LED_GRN	(Gpio::Port::PORT1, 0, hal::pinDirection::Output, Gpio::mode::Inactive, true);
Gpio LED_BLUE	(Gpio::Port::PORT1, 1, hal::pinDirection::Output, Gpio::mode::Inactive, true);
Gpio LED_RED	(Gpio::Port::PORT1, 2, hal::pinDirection::Output, Gpio::mode::Inactive, true);
Gpio BTN_USER	(Gpio::Port::PORT0, 4, hal::pinDirection::Input, Gpio::mode::PullDown, true);

void funcion (hal::IGpio &boton){
	static uint32_t cnt = 0;
	if(boton.read()){
		cnt++;
		if(cnt == 0xFFFF){
			LED_RED.write(false);
			LED_BLUE.write(true);
			cnt = 0;
		}
	}
	LED_BLUE.write(false);
}


int main(void) {
	inicOScilador();

	LED_GRN.write(false);
	LED_RED.write(false);
	LED_BLUE.write(false);
	Gpio LED_RED_2	(Gpio::Port::PORT1, 2, hal::pinDirection::Output, Gpio::mode::Inactive, true);

	if(LED_RED_2.isValid()){
		LED_BLUE.write(true);
		LED_GRN.write(false);
	}
	else {
		LED_BLUE.write(false);
		LED_GRN.write(true);
	}
    // TODO: insert code here

    // Force the counter to be placed into memory
    volatile static int i = 0 ;
    // Enter an infinite loop, just incrementing a counter
    while(1) {
        i++ ;
        // "Dummy" NOP to allow source level single
        // stepping of tight while() loop
        __asm volatile ("nop");
    }
    return 0 ;
}
