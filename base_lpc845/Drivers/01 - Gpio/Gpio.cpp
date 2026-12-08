/*
 * Gpio.cpp
 *
 *  Created on: 4 dic. 2026
 *      Author: joe
 */


#include "Gpio.hpp"
#define SYSCON_SYSAHBCLKCTRL0_GPIO0_MASK (64U)
#define SYSCON_SYSAHBCLKCTRL0_GPIO1_MASK (1048576U)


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

void Gpio::initGpio(hal::pinDirection dir, const Gpio::IOConfig& ioCfg){
	const uint8_t pin = getPin();
	const uint8_t port = getPort();
	const uint8_t ioconIdx = (port == 0U) ? IOCON_INDEX_PIO0[pin] : IOCON_INDEX_PIO1[pin];
	// Habilitación de clock del IOCONFIG
	SYSCON->SYSAHBCLKCTRL0 |= SYSCON_SYSAHBCLKCTRL0_IOCONFIG_MASK;
	SYSCON->SYSAHBCLKCTRL0 |= (SYSCON_SYSAHBCLKCTRL0_GPIO0_MASK | SYSCON_SYSAHBCLKCTRL0_GPIO1_MASK);
	// configuraciones especiales para los pines que poseen I2C mode y DAC Mode
	if(port == 0U && ((pin == 11U) ||(pin == 10U)) ){
		IOCON->PIO[ioconIdx] &= ~IOCON_I2CMODE_MASK;
		IOCON->PIO[ioconIdx] |= IOCON_I2CMODE(ioCfg.bits.i2cMode);
	}
	else if(port == 0U && (pin == 17U)){
		IOCON->PIO[ioconIdx] &= ~IOCON_DACMODE_MASK;
		IOCON->PIO[ioconIdx] |= IOCON_DACMODE(ioCfg.bits.dacMode);
	}

	else{
		// Configuración del modo eléctrico
		IOCON->PIO[ioconIdx] &= ~IOCON_MODE_MASK;
		IOCON->PIO[ioconIdx] |= IOCON_MODE(ioCfg.bits.mode);

		// Configuración de la histerésis
		IOCON->PIO[ioconIdx] &= ~IOCON_HYS_MASK;
		IOCON->PIO[ioconIdx] |= IOCON_HYS(ioCfg.bits.hysteresis);

		// Configuración del open drain
		IOCON->PIO[ioconIdx] &= ~IOCON_OD_MASK;
		IOCON->PIO[ioconIdx] |= IOCON_OD(ioCfg.bits.openDrain);
	}

	if(dir == hal::pinDirection::Input){
		// Configuración de la inversión
		IOCON->PIO[IOCON_INDEX_PIO0[pin]] &= ~IOCON_INV_MASK;
		IOCON->PIO[IOCON_INDEX_PIO0[pin]] |= IOCON_INV(ioCfg.bits.invert);

		// Configuración del filtro digital, común a todos los pines
		IOCON->PIO[IOCON_INDEX_PIO0[pin]] &= ~IOCON_SMODE_MASK;
		IOCON->PIO[IOCON_INDEX_PIO0[pin]] |= IOCON_SMODE(ioCfg.bits.filterMode);

		IOCON->PIO[IOCON_INDEX_PIO0[pin]] &= ~IOCON_CLKDIV_MASK;
		IOCON->PIO[IOCON_INDEX_PIO0[pin]] |= IOCON_CLKDIV(ioCfg.bits.filterClkDiv);
	}

	// deshabilitación del clk
	SYSCON->SYSAHBCLKCTRL0 &= ~SYSCON_SYSAHBCLKCTRL0_IOCONFIG_MASK;

	setDirection(dir);
}

void Gpio::setDirection(hal::pinDirection dir){
	if (!isValid()) {
		return;
	}

	const uint32_t bit = (1UL << getPin());

	if (dir == hal::pinDirection::Output) {
		GPIO->DIRSET[getPort()] = bit;
	} else {
		GPIO->DIRCLR[getPort()] = bit;
	}
	_direction = dir;
}



void Gpio::write(bool value) {
	if(!isValid()){
		return;
	}

	const bool physicalLevel = _activeLow ? !value : value;
	const uint32_t bit = (1UL << getPin());

	if(physicalLevel)
		GPIO->SET[getPort()] = bit; // Escribir ceros no generan efectos
	else{
		GPIO->CLR[getPort()] = bit;
	}

}

bool Gpio::read() const {

	const bool physicalLevel = (GPIO->B[getPort()][getPin()] != 0U);
	return _activeLow ? !physicalLevel : physicalLevel;

}

void Gpio::toggle() {
    if (!isValid()) {
        return;
    }
    GPIO->NOT[getPort()] = (1UL << getPin());

}

} // namespace lpc845


