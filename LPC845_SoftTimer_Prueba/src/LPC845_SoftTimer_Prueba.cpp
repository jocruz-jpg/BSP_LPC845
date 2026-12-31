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
Gpio BTN_USER	(Gpio::Port::PORT0, 4, hal::pinDirection::Input,  Gpio::mode::PullDown, true);
Gpio BTN_ISP	(Gpio::Port::PORT0, 12, hal::pinDirection::Input,  Gpio::mode::PullDown, true);

DigitalInput BOTON_ISP(BTN_ISP, 25);
DigitalOutput LED_R(LED_RED, false, 50);

void funcion(hal::IGpio& boton, hal::ISoftTimer& timer, uint32_t nowTicks) {
    static bool lastRaw = false;
    static bool stableState = false;
    static uint32_t lastChangeTick = 0U;
    constexpr uint32_t DEBOUNCE_TICKS = 25U; // Ajustar según resolución de ITickSource

    const bool raw = boton.read();
    if (raw != lastRaw) {
        lastRaw = raw;
        lastChangeTick = nowTicks;
    }

    if ((nowTicks - lastChangeTick) >= DEBOUNCE_TICKS && raw != stableState) {
        const bool prevStable = stableState;
        stableState = raw;

        // Flanco de bajada (soltar botón): alterna start/stop para probar ambos caminos.
        if (prevStable && !stableState) {
            if (timer.isRunning()) {
                timer.stop();
            } else {
                timer.start();
            }
        }
    }
}

void calleable(void* timer){
	LED_GRN.toggle();
	LED_BLUE.toggle();
	hal::ISoftTimer * ptrTmr = reinterpret_cast<hal::ISoftTimer*>(timer);
	ptrTmr->start();
	return;
}

void call2 (void* timer){
	LED_GRN.toggle();
	LED_BLUE.toggle();
	hal::ISoftTimer * ptrTmr = reinterpret_cast<hal::ISoftTimer*>(timer);
	ptrTmr->start();
}

int main(void) {
	inicOScilador();

	LED_GRN.write(false);
	LED_RED.write(false);
	LED_BLUE.write(false);
	Gpio LED_RED_2	(Gpio::Port::PORT1, 2, hal::pinDirection::Output, Gpio::mode::Inactive, true);

	SoftTimerManager TIMER_MANAGER;

	// Comfiguración de un timer
	SoftTimer tmr_1;
	SoftTimer tmr_2;
	tmr_1.configure(5, hal::ISoftTimer::Mode::OneShot);
	tmr_1.setCallback(calleable, &tmr_2);

	tmr_2.configure(5, hal::ISoftTimer::Mode::OneShot);
	tmr_2.setCallback(call2, &tmr_1);


	TIMER_MANAGER.registerTimer(&tmr_1);
	TIMER_MANAGER.registerTimer(&tmr_2);
	// Referencia Singleton del sistick
	Firmware::SysTickSource& SYSTICK = Firmware::SysTickSource::instance();
	// CONFIGURACION, PERIODO EN MICROS, PERIODO DEL OSCILADO, DIVISOR DEL CLOCK
	SYSTICK.init(1000, 30E6, Firmware::SysTickSource::ClockSource::ProcessorClock);
	SYSTICK.subscribe(&TIMER_MANAGER);
	SYSTICK.subscribe(&LED_R);
	SYSTICK.subscribe(&BOTON_ISP);
	SYSTICK.enable();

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
    tmr_1.start();
    // Enter an infinite loop, just incrementing a counter
    while(1) {
    	SYSTICK.dispatchPendingTicks();
    	uint32_t tickActual = SYSTICK.getTotalTicks();
    	if(BOTON_ISP.consumeFalling()){
    		if(BOTON_ISP.consumeRising()){
    			LED_R.toggle();
    		}
    	}

    	funcion(BTN_USER, tmr_1, tickActual);
    	i++ ;
        // "Dummy" NOP to allow source level single
        // stepping of tight while() loop
        __asm volatile ("nop");
    }
    return 0 ;
}
