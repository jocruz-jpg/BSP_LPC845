/*
 * Pin.hpp
 *
 *  Created on: 3 dic. 2026
 *      Author: joe
 *  @file   Pin.hpp
 *  @brief  Interfaz base inline (header-only) para gestión de pines con máscara de ocupación.
 *  @date   3 Dic. 2026
 */

#ifndef PIN_HPP_
#define PIN_HPP_

#include "types.h"

#define MAX_PORTS 4U

namespace Core::Interfaces {

enum class PinError : uint8_t {
	None = 0,
	OutOfLimit,
	PinBusy
};

class Pin {
public:
	PinError getError() const { return error_; }
	bool isValid() const { return error_ == PinError::None; }

	// Libera el pin de la máscara si ha sido declarado anteriormente
	inline ~Pin() {
		if (claimed_ && port_ < MAX_PORTS) {
			occupied_.portMask[port_] &= ~(1UL << pin_);
		}
	}

protected:
	/**
	 * @brief Recibe el pin y port a configurar, el número de puertos del MCU y la cantidad de pines por puerto.
	 */
	inline Pin(uint8_t port, uint8_t pin, uint8_t numPorts, const uint8_t* pinsPerPort)
		: port_(port), pin_(pin) {

		// Verifica los límites de pines por puerto
		if (pinsPerPort == nullptr || port >= numPorts || pin >= pinsPerPort[port]) {
			error_ = PinError::OutOfLimit;
			return;
		}

		// Verifica si el pin está desocupado
		const uint32_t bit = (1UL << pin);
		if ((occupied_.portMask[port] & bit) != 0U) {
			error_ = PinError::PinBusy;
			return;
		}

		occupied_.portMask[port] |= bit;
		claimed_ = true;
		error_ = PinError::None;
	}

	uint8_t getPort() const { return port_; }
	uint8_t getPin() const { return pin_; }

private:
	/**
	 * @brief Estructura para enmascarar pines declarados.
	 */
	struct OccupiedMask {
		uint32_t portMask[MAX_PORTS] = {0};
	};

	/**
	 * @brief Máscara de pines ya declarados.
	 */
	static OccupiedMask occupied_;

	uint8_t port_;
	uint8_t pin_;
	PinError error_ = PinError::None;

	/**
	 * @brief Registra si el pin X en el puerto Y ha sido declarado por algún periférico.
	 */
	bool claimed_ = false;
}; /* Pin */

// Definición inline en cabecera (C++17+) para evitar duplicados al enlazar múltiples unidades
inline Pin::OccupiedMask Pin::occupied_{};

} // namespace hal

#endif /* PIN_HPP_ */
