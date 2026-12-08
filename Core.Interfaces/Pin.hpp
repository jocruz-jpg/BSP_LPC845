/*
 * Pin.hpp
 *
 *  Created on: 3 dic. 2026
 *      Author: joe
 */

#ifndef PIN_HPP_
#define PIN_HPP_
#include "types.h"

#define MAX_PORTS 4U

namespace hal {

enum class pinError: uint8_t {None = 0, OutOfLimits, PinBusy};


class Pin {
public:
	pinError getError() const { return _error; }
	bool isValid() {return _error == pinError::None; }

protected:
	/*
	 * @brief Recibe el pin y port a configurar, el número de puertos del MCU y la cantidad de Pines por puerto
	 */
	Pin(uint8_t port, uint8_t pin, uint8_t numPorts, const uint8_t* pinsPerPort);
	uint8_t getPort() const { return _port; }
	uint8_t getPin() const {return _pin; }
private:
	/*
	 * @ brief	estructura para enmascar pines declarados
	 */
	struct occupiedMask{
		uint32_t portMask[MAX_PORTS] = {0};
	};

	/*
	 * @brief	Mascara de pines ya declarados
	 */
	static occupiedMask _occupied;
	uint8_t _pin;
	uint8_t _port;
	pinError _error = pinError::None;

	/*
	 * @brief	registra si el X pin en el Y puerto ha sido declarado por algún periféricos
	 */
	bool _claimed;
}; /* PIN */

} /* HAL */



#endif /* PIN_HPP_ */
