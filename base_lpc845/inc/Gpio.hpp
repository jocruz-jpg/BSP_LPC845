/*
 * Gpio.hpp
 *
 *  Created on: 3 dic. 2026
 *      Author: joe
 */

#ifndef GPIO_HPP_
#define GPIO_HPP_
#include "LPC845Pin.hpp"
#include "IGpio.hpp"


namespace LPC845 {

class Gpio: public lpc845::LPC845Pin, public hal::IGpio{
public:
	enum class mode: uint8_t { Inactive  =0x00, PullDown = 0x01, PullUp = 0x02, Repeater = 0x03};
	// TODO: ENUMS DE FILTER MODE
	// TODO: REVISAR IMPLEMENTACIÓN
	struct IOConfig{
		uint16_t mode:2;
		uint16_t hysterisis:1;
		uint16_t inputInvert:1;
		uint16_t openDrain: 1;
		uint16_t filterMode: 2;
		uint16_t filterClkDiv:3;
		uint16_t reserved: 7;
	};

public:

	// Interfaz portable
	void setDirection(hal::PinDirection dir) override;
	void write(bool value) override;
	bool read() const override;
	void toggle() override;
};

}


#endif /* GPIO_HPP_ */
