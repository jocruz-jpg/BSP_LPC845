/*
 * @file LPC845Pin.hpp
 * @brief Clase base de pin para el LPC845 sobre `hal::Pin`.
 */

#ifndef FIRMWARE_LPC845_PIN_HPP_
#define FIRMWARE_LPC845_PIN_HPP_

#include <cstdint>
#include "Pin.hpp"
#include "LPC845Iocon.hpp"

namespace Lpc845::Firmware {

/**
 * @brief Representa y valida un pin físico del LPC845.
 */
class LPC845Pin : public Core::Interfaces::Pin {
public:
    using Port = Firmware::Port;

    /**
     * @brief Obtiene el índice IOCON asociado al pin.
     * @return Índice en `IOCON->PIO[]` o `0xFFU` si no aplica.
     */
    uint8_t getIoconIndex() const;

protected:
    /**
     * @brief Construye y valida el pin contra los límites del encapsulado.
     * @param port Puerto físico.
     * @param pin Número de pin dentro del puerto.
     */
    LPC845Pin(Port port, uint8_t pin);
};

} // namespace Lpc845::Firmware

#endif // FIRMWARE_LPC845_PIN_HPP_
