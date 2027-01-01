/**
 * @file LPC845Iocon.hpp
 * @brief Definiciones de IOCON, tablas de índices y configuración de pines para LPC845.
 * @date 2027-ENE-01
 * @author Joe N. Cruz (jocruz@frba.utn.edu.ar)
 */

#ifndef FIRMWARE_LPC845_IOCON_HPP_
#define FIRMWARE_LPC845_IOCON_HPP_

#include <cstdint>
#include "LPC845.h"

namespace Lpc845::Firmware {

/** @brief Puertos físicos disponibles en el LPC845. */
enum class Port : uint8_t {
    Port0 = 0U,
    Port1 = 1U
};

/** @brief Modo eléctrico del pin. */
enum class PullMode : uint8_t {
    Inactive = 0U, /**< Entrada/salida sin pull. */
    PullDown = 1U, /**< Resistencia de pull-down. */
    PullUp   = 2U, /**< Resistencia de pull-up. */
    Repeater = 3U  /**< Resistencia dinámica para mantener estado. */
};

/** @brief Modo del filtro digital (SMODE). */
enum class FilterMode : uint8_t {
    Bypass = 0U,
    Clock1 = 1U,
    Clock2 = 2U,
    Clock3 = 3U
};

/** @brief Divisor de clock del filtro digital (CLKDIV). */
enum class ClkDiv : uint8_t {
    Div0 = 0U,
    Div1 = 1U,
    Div2 = 2U,
    Div3 = 3U,
    Div4 = 4U,
    Div5 = 5U,
    Div6 = 6U,
    Div7 = 7U
};

/** @brief Modo I2C (aplica únicamente a PIO0_10 y PIO0_11). */
enum class I2cMode : uint8_t {
    FastMode     = 0U,
    Gpio         = 1U, /**< Requiere pull-up externo para salida GPIO. */
    FastModePlus = 2U
};

/**
 * @brief Configuración de registro IOCON para un pin del LPC845.
 *
 * `PIO0_10` y `PIO0_11` usan `i2cMode`; `PIO0_17` usa `dacMode`.
 */
struct IOConfig {
    union {
        struct {
            uint16_t mode         : 2; /**< Excepto PIO0_10 y PIO0_11. */
            uint16_t hysteresis   : 1; /**< Excepto PIO0_10 y PIO0_11. */
            uint16_t invert       : 1; /**< Inversión de entrada en hardware. */
            uint16_t openDrain    : 1; /**< Excepto PIO0_10 y PIO0_11. */
            uint16_t filterMode   : 2;
            uint16_t filterClkDiv : 3;
            uint16_t dacMode      : 1; /**< Solo PIO0_17. */
            uint16_t i2cMode      : 2; /**< Solo PIO0_10 y PIO0_11. */
            uint16_t reserved     : 3;
        } bits;
        uint16_t mask;
    };

    /** @brief Limpia todos los bits de configuración. */
    void clear() {
        mask = 0U;
    }
};

/**
 * @brief Genera una configuración IOCON por defecto.
 * @param pull Modo de pull inicial.
 * @return Estructura `IOConfig` inicializada.
 */
inline IOConfig makeDefaultConfig(PullMode pull = PullMode::PullUp) {
    IOConfig cfg{};
    cfg.clear();
    cfg.bits.mode = static_cast<uint16_t>(pull);
    cfg.bits.hysteresis = 1U;
    return cfg;
}

/**
 * @brief Obtiene el índice en `IOCON->PIO[]` para un par `(port, pin)`.
 * @param port Puerto físico.
 * @param pin Número de pin dentro del puerto.
 * @return Índice válido o `0xFFU` si no está mapeado.
 */
uint8_t getIoconIndex(Port port, uint8_t pin);

/**
 * @brief Verifica si el pin existe en el encapsulado soportado por la tabla IOCON.
 * @param port Puerto físico.
 * @param pin Número de pin dentro del puerto.
 * @return `true` si el pin está mapeado.
 */
bool isPinMapped(Port port, uint8_t pin);

/**
 * @brief Escribe `ioCfg` en `IOCON->PIO[]` sin modificar el estado de `SYSCON`.
 * @param port Puerto físico.
 * @param pin Número de pin dentro del puerto.
 * @param ioCfg Configuración a aplicar.
 * @param configureInputFields `true` para actualizar inversión y filtro digital.
 */
void applyIoconConfig(Port port,
                      uint8_t pin,
                      const IOConfig& ioCfg,
                      bool configureInputFields);

} // namespace Lpc845::Firmware

#endif // FIRMWARE_LPC845_IOCON_HPP_
