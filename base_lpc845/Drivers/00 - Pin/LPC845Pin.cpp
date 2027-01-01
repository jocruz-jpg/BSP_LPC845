/**
 * @file LPC845Pin.cpp
 */

#include "LPC845Pin.hpp"

namespace Lpc845::Firmware {

namespace {

// Encapsulado LQFP48: 32 pines en PORT0, 10 en PORT1.
constexpr uint8_t kPinsPerPort[] = { 32U, 10U };

} // namespace

LPC845Pin::LPC845Pin(Port port, uint8_t pin)
    : Core::Interfaces::Pin(static_cast<uint8_t>(port),
               pin,
               static_cast<uint8_t>(sizeof(kPinsPerPort) / sizeof(kPinsPerPort[0])),
               kPinsPerPort) {}

uint8_t LPC845Pin::getIoconIndex() const {
    if (!isValid()) {
        return 0xFFU;
    }
//    return Firmware::getIoconIndex(port, pin)
    return Firmware::getIoconIndex(static_cast<Port>(getPort()), getPin());
}

} // namespace Lpc845::Firmware
