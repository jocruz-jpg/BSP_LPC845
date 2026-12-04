/*
 * Gpio.cpp
 *
 *  Created on: 4 dic. 2026
 *      Author: joe
 */


#include "Gpio.hpp"

namespace lpc845 {


Gpio::IOConfig makeDefaultConfig(Gpio::mode pull) {
    Gpio::IOConfig cfg{};
    cfg.bits.mode= static_cast<uint16_t>(pull);
    cfg.bits.hysteresis = 1U;
    return cfg;
}


Gpio::Gpio(Port port,
           uint8_t pin,
           hal::pinDirection dir,
           mode pull,
           bool activeLow)
    : Gpio(port, pin, dir, makeDefaultConfig(pull), activeLow) {}

Gpio::Gpio(Port port,
           uint8_t pin,
           hal::pinDirection dir,
           const Gpio::IOConfig& ioCfg,
           bool activeLow)
    : lpc845::LPC845Pin(port, pin), _activeLow(activeLow), _direction(dir)
{
	if (!isValid()) {
		return; // OutOfLimit o PinBusy: no tocar registros
	}

	initGpio(dir, ioCfg);
}

void Gpio::setDirection(hal::pinDirection dir){

}


void Gpio::initGpio(hal::pinDirection dir, const Gpio::IOConfig& ioCfg) {
    // 1. Escribir ioCfg en el registro IOCON correspondiente a (port(), pin())
    // 2. Configurar dirección inicial en GPIO DIR / DIRSET / DIRCLR
    setDirection(dir);
}

void Gpio::write(bool value) {
    //const bool physicalLevel = _activeLow ? !value : value;
    // Escribir physicalLevel al registro GPIO
}

bool Gpio::read() const {
    const bool physicalLevel = false; // Leer registro GPIO
    return _activeLow ? !physicalLevel : physicalLevel;
}

} // namespace lpc845


