/**
 * @file IDigitalInput.hpp
 * @brief Contrato abstracto para entradas digitales filtradas por muestreo periódico.
 * @ingroup CoreInterfaces
 *
 * Desacopla la lógica de aplicación del hardware (GPIO, IOCON, SysTick) y de
 * las interrupciones externas (que se modelan en un módulo aparte, p. ej. PinInterrupt).
 */

#ifndef CORE_INTERFACES_IDIGITAL_INPUT_HPP
#define CORE_INTERFACES_IDIGITAL_INPUT_HPP

#include <cstdint>

namespace Core::Interfaces {

/**
 * @brief Interfaz para una entrada digital con antirrebote basado en ticks sucesivos.
 *
 * El estado estable (`read()`) solo cambia cuando se observan `requiredTicks`
 * muestras consecutivas e iguales. Los flancos (`isRising()`, `isFalling()`) se
 * derivan de las transiciones de ese estado estable y quedan latentes como banderas
 * explícitas hasta ser limpiadas o consumidas por el consumidor.
 */
class IDigitalInput {
public:
    virtual ~IDigitalInput() = default;

    /**
     * @brief Configura el umbral de antirrebote en cantidad de ticks sucesivos iguales.
     * @param requiredTicks Cantidad mínima de ticks consecutivos para aceptar un cambio.
     *        Un valor de 0 o 1 suele equivaler a aceptación inmediata (según implementación).
     */
    virtual void setDebounceTicks(uint32_t requiredTicks) = 0;

    /**
     * @brief Obtiene el umbral de antirrebote configurado actualmente.
     * @return Cantidad de ticks sucesivos requeridos.
     */
    virtual uint32_t getDebounceTicks() const = 0;

    /**
     * @brief Devuelve el último estado lógico estable (ya filtrado).
     * @return `true` si el estado estable es activo/alto, `false` en caso contrario.
     */
    virtual bool read() const = 0;

    /**
     * @brief Indica si ocurrió un flanco de subida estable pendiente de atender.
     * @return `true` si hay bandera de flanco ascendente activa.
     */
    virtual bool isRising() const = 0;

    /**
     * @brief Indica si ocurrió un flanco de bajada estable pendiente de atender.
     * @return `true` si hay bandera de flanco descendente activa.
     */
    virtual bool isFalling() const = 0;

    /**
     * @brief Limpia ambas banderas explícitas de flanco (subida y bajada).
     */
    virtual void clearEdge() = 0;

    /**
     * @brief Lee y limpia de forma atómica la bandera de flanco de subida.
     * @return Estado previo de la bandera `rising`.
     */
    virtual bool consumeRising() = 0;

    /**
     * @brief Lee y limpia de forma atómica la bandera de flanco de bajada.
     * @return Estado previo de la bandera `falling`.
     */
    virtual bool consumeFalling() = 0;

    /**
     * @brief Reinicia contadores internos de muestreo/antirrebote y limpia banderas.
     */
    virtual void reset() = 0;

    /**
     * @brief Conversión explícita al último estado estable.
     * @return Equivalente a `read()`.
     */
    explicit operator bool() const { return read(); }

    /**
     * @brief Negación lógica sobre el último estado estable.
     * @return Equivalente a `!read()`.
     */
    bool operator!() const { return !read(); }
};

} // namespace hal

#endif // CORE_INTERFACES_IDIGITAL_INPUT_H
