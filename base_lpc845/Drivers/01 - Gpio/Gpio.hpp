/*
 * Gpio.hpp
 *
 *  Created on: 3 dic. 2026
 *      Author: joe
 */

#ifndef GPIO_HPP_
#define GPIO_HPP_

#include <cstdint>
#include "LPC845Pin.hpp"
#include "IGpio.hpp"
#include "Pin.hpp"
#include "../../Firmware/LPC845.h"

namespace lpc845 {

const uint8_t IOCON_INDEX_PIO0[] = { 17,11,6,5,4,3,16,15,4,13,8,7,2,1,18,10,9,0,30,29,28,27,26,25,24,23,22,21,20,0,0,35};
const uint8_t IOCON_INDEX_PIO1[] = { 36,37,3,41,42,43,46,49,31,32,55,54,33,34,39,40,44,45,47,48,52,53,0,0,0,0,0,0,0,50,51};


class Gpio: public lpc845::LPC845Pin, public hal::IGpio{

public:

	/** @brief Modo eléctrico del pin */
	enum class mode: uint8_t {
		Inactive 	= 0U,	/* (I/O) directo*/
		PullDown 	= 1U, 	/* (I) Resistencia de pulldown */
		PullUp 		= 2U,	/* (I) Resistencia de pullup */
		Repeater 	= 3U	/* (I) Resistencia dinámica para mantener un valor conocido*/
	};

	enum class sMode: uint8_t {Bypass = 0U, Clock_1 = 1U, Clock_2 = 2U, Clock_3 = 3U};
	enum class clkDiv: uint8_t {Div_0 = 0U, Div_1 = 1U, Div_2 = 2U, Div_3 = 3U,
		Div_4 = 4U, Div_5 = 5U, Div_6 = 6U, Div_7 = 7U};

	/** @brief Modo del I2C */
	enum class i2cMode: uint8_t {
		FastMode 		= 0U,
		Gpio 			= 1U, /* Requires external pull-up for GPIO output function.*/
		FastModePlus 	= 2U
	};

	// TODO: ENUMS DE FILTER MODE
	// TODO: REVISAR IMPLEMENTACIÓN

	/*
	 * @brief Estructura ligera de configuración genérica.
	 * @details		Los PIO10 y PIO 11 no poseen mode, hys, opDrain. En su
	 * 				lugar poseen I2CMODE.
	 */

	struct IOConfig {
		union {
			struct {
			uint16_t mode:			2; /* Except PIO_10 Y PIO_11 */
			uint16_t hysteresis:	1; /* Except PIO_10 Y PIO_11 */
			uint16_t invert:		1; /* Combina el reg o el soft */
			uint16_t openDrain:		1; /* Except PIO_10 Y PIO_11 */
			uint16_t filterMode: 	2;
			uint16_t filterClkDiv:	3;
			uint16_t dacMode: 		1; /* Only PIO_17*/
			uint16_t i2cMode: 		2; /* Only PIO_11 y PIO_10*/
			uint16_t reserved: 		3;
			}bits;
			uint16_t mask;
		};
		void clear(){
			this->mask = 0x00;
		}
	};

public:
	// Constructor cómodo (sin tener que armar IOConfig a mano)

	Gpio(Port port,
			uint8_t pin,
	        hal::pinDirection dir,
	        mode pull = mode::PullUp,
	        bool activeLow = false);

	// Constructor con configuración IOCON explícita
	Gpio(Port port,
			uint8_t pin,
	        hal::pinDirection dir,
	        const Gpio::IOConfig& ioCfg,
	        bool activeLow = false);

	// Interfaz portable
	void setDirection(hal::pinDirection dir) override;
	void write(bool value) override;
	bool read() const override;
	void toggle() override;

private:
	bool _activeLow;
	hal::pinDirection _direction;
	void initGpio(hal::pinDirection dir, const Gpio::IOConfig& ioCfg);
};

}


#endif /* GPIO_HPP_ */
