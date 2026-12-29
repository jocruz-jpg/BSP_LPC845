/*
 * LPC845Pin.hpp
 *
 *  Created on: 3 dic. 2026
 *      Author: joe
 */

#ifndef LPC845PIN_HPP_
#define LPC845PIN_HPP_
#include <cstdint>
#include "types.h"
#include "Pin.hpp"

namespace lpc845 {

class LPC845Pin: public hal::Pin{
public:
	enum class Port: uint8_t {PORT0, PORT1};
protected:
	LPC845Pin (Port port, uint8_t pin);
};

} /* namespace */



#endif /* LPC845PIN_HPP_ */
