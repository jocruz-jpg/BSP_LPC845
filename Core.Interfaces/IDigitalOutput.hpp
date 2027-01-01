/**
 * @file IDigitalOutput.hpp
 * @brief Contrato abstracto para salidas digitales con soporte de refresco periódico.
 * @ingroup CoreInterfaces
 *
 * Permite escribir, leer el último valor lógico cargado, alternar y forzar
 * el refuerzo de la salida hacia el hardware subyacente.
 */

#ifndef CORE_INTERFACES_IDIGITAL_OUTPUT_HPP
#define CORE_INTERFACES_IDIGITAL_OUTPUT_HPP

#include <cstdint>

namespace Core::Interfaces {

/**
 * @brief Interfaz para una salida digital lógica.
 *
 * Mantiene separado el valor lógico deseado (`read()`) del mecanismo concreto
 * de escritura o refresco periódico (p. ej. un observador de ticks).
 */
class IDigitalOutput {
public:
    virtual ~IDigitalOutput() = default;

    /**
     * @brief Carga un nuevo estado lógico y lo propaga al hardware.
     * @param value Estado lógico deseado (`true` = activo/alto, `false` = inactivo/bajo).
     */
    virtual void write(bool value) = 0;

    /**
     * @brief Devuelve el último estado lógico cargado en la salida.
     * @return Último valor escrito mediante `write()`, `toggle()` o `operator=`.
     */
    virtual bool read() const = 0;

    /**
     * @brief Invierte el estado lógico actual y lo aplica al hardware.
     */
    virtual void toggle() = 0;

    /**
     * @brief Configura el período de refresco automático en ticks (0 = deshabilitado).
     * @param periodTicks Cantidad de ticks entre refuerzos del último valor cargado.
     */
    virtual void setRefreshPeriodTicks(uint32_t periodTicks) = 0;

    /**
     * @brief Obtiene el período de refresco configurado actualmente.
     * @return Período en ticks (0 si el refresco periódico está deshabilitado).
     */
    virtual uint32_t getRefreshPeriodTicks() const = 0;

    /**
     * @brief Reenvía explícitamente el último estado lógico cargado al hardware.
     */
    virtual void refresh() = 0;

    /**
     * @brief Asignación booleana idiomática para escribir la salida.
     * @param value Estado lógico deseado.
     * @return Referencia a esta misma instancia.
     */
    IDigitalOutput& operator=(bool value) {
        write(value);
        return *this;
    }
};

} // namespace hal

#endif // CORE_INTERFACES_IDIGITAL_OUTPUT_H
