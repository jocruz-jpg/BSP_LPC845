/*
 * @file
 * @brief
 * @date		3 Dic. 2026
 */

#include "Pin.hpp"

namespace hal {

Pin::OccupiedMask Pin::occupied_{};

Pin::Pin(uint8_t port, uint8_t pin, uint8_t numPorts, const uint8_t* pinsPerPort)
    : port_(port), pin_(pin) {

    // Verifica los límites de pines por puerto
	if (pinsPerPort == nullptr || port >= numPorts || pin >= pinsPerPort[port]) {
        error_ = PinError::OutOfLimit;
        return;
    }

	// Verifica si el pin está desocupado
    const uint32_t bit = (1UL << pin);
    if ( (occupied_.portMask[port] & bit) != 0U) {
        error_ = PinError::PinBusy;
        return;
    }

    occupied_.portMask[port] |= bit;
    claimed_ = true;
    error_ = PinError::None;
}

Pin::~Pin() {
	// Libera e pin de la máscara si a sido declarado anteriormente
    if (claimed_ && port_ < MAX_PORTS) {
        occupied_.portMask[port_] &= ~(1UL << pin_);
    }
}

} // namespace hal

