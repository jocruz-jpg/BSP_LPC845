/**
 * @file Gpio.cpp
 */

#include "Gpio.hpp"

namespace Lpc845::Drivers {

namespace {

constexpr uint32_t kSysconGpio0Mask = (1UL << 6);
constexpr uint32_t kSysconGpio1Mask = (1UL << 20);

} // namespace

Gpio::Gpio(Port port,
           uint8_t pin,
           PinDirection dir,
           PullMode pull,
           bool activeLow)
    : Gpio(port, pin, dir, Firmware::makeDefaultConfig(pull), activeLow)
{

}

Gpio::Gpio(Port port,
           uint8_t pin,
           PinDirection dir,
           const IOConfig& ioCfg,
           bool activeLow)
    : Firmware::LPC845Pin(port, pin),
      _activeLow(activeLow),
      _direction(dir)
{
	if (!isValid()) {
        return;
    }
    initGpio(dir, ioCfg);
}

void Gpio::initGpio(PinDirection dir, const IOConfig& ioCfg) {
    const Port port = static_cast<Port>(getPort());
    const uint8_t pin = getPin();

    SYSCON->SYSAHBCLKCTRL0 |= (kSysconGpio0Mask | kSysconGpio1Mask);

    const uint32_t prevClk = SYSCON->SYSAHBCLKCTRL0;
    SYSCON->SYSAHBCLKCTRL0 |= SYSCON_SYSAHBCLKCTRL0_IOCONFIG_MASK;

    Firmware::applyIoconConfig(port, pin, ioCfg, dir == PinDirection::Input);

    if ((prevClk & SYSCON_SYSAHBCLKCTRL0_IOCONFIG_MASK) == 0U) {
        SYSCON->SYSAHBCLKCTRL0 &= ~SYSCON_SYSAHBCLKCTRL0_IOCONFIG_MASK;
    }

    setDirection(dir);
}

void Gpio::setDirection(PinDirection dir) {
    if (!isValid()) {
        return;
    }

    const uint32_t bit = (1UL << getPin());
    if (dir == PinDirection::Output) {
        GPIO->DIRSET[getPort()] = bit;
    } else {
        GPIO->DIRCLR[getPort()] = bit;
    }
    _direction = dir;
}

void Gpio::write(bool value) {
    if (!isValid()) {
        return;
    }

    const bool physicalLevel = _activeLow ? !value : value;
    const uint32_t bit = (1UL << getPin());

    if (physicalLevel) {
        GPIO->SET[getPort()] = bit;
    } else {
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

} // namespace Lpc845::Drivers
