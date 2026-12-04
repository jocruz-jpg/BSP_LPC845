/*
 * LPC845Pin.cpp
 *
 *  Created on: 4 dic. 2026
 *      Author: joe
 */

#include "LPC845Pin.hpp"

namespace lpc845 {

namespace {
// Encapsulado LQFP48
constexpr uint8_t kPinsPerPort[] = {32, 10};
}

LPC845Pin::LPC845Pin(Port port, uint8_t pin):
		hal::Pin(static_cast<uint8_t>(port),
				pin,
				static_cast<uint8_t>(sizeof(kPinsPerPort) / sizeof(kPinsPerPort[0])),
				kPinsPerPort) {}


} /* namespace */


