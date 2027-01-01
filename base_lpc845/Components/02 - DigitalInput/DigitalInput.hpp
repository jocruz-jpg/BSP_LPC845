/**
 * @file DigitalInput.hpp
 * @brief Entrada digital filtrada por ticks con detección explícita de flancos.
 */

#ifndef COMPONENTS_DIGITALINPUT_DIGITAL_INPUT_HPP_
#define COMPONENTS_DIGITALINPUT_DIGITAL_INPUT_HPP_

#include <cstdint>
#include "IDigitalInput.hpp"
#include "ITickObserver.hpp"

namespace Core::Interfaces {
class IGpio;
} // namespace Core::Interfaces

namespace Lpc845::Components {

/**
 * @brief Implementación de entrada digital con antirrebote por conteo de ticks sucesivos.
 *
 * Compone una referencia a `Core::Interfaces::IGpio` sin memoria dinámica.
 * Las banderas de flanco se activan al cambiar el estado estable y permanecen
 * latentes hasta ser limpiadas o consumidas.
 */
class DigitalInput final : public Core::Interfaces::IDigitalInput,
                           public Core::Interfaces::ITickObserver {
public:
    /**
     * @brief Construye una entrada digital sobre un `IGpio` ya inicializado.
     * @param gpio Referencia al GPIO subyacente (debe superar el ciclo de vida de esta instancia).
     * @param debounceTicks Ticks sucesivos iguales requeridos para aceptar un cambio.
     * @param initialSampleAsStable Si es `true`, toma la lectura inicial como estado estable.
     */
    explicit DigitalInput(Core::Interfaces::IGpio& gpio,
                          uint32_t debounceTicks = 5U,
                          bool initialSampleAsStable = false);

    ~DigitalInput() override = default;

    DigitalInput(const DigitalInput&) = delete;
    DigitalInput& operator=(const DigitalInput&) = delete;

    /** @brief Configura el umbral de ticks consecutivos para el antirrebote. */
    void setDebounceTicks(uint32_t requiredTicks) override;

    /** @brief Devuelve el umbral de ticks configurado. */
    uint32_t getDebounceTicks() const override;

    /** @brief Devuelve el último estado estable leído. */
    bool read() const override;

    /** @brief Indica si ocurrió un flanco de subida estable pendiente de limpiar. */
    bool isRising() const override;

    /** @brief Indica si ocurrió un flanco de bajada estable pendiente de limpiar. */
    bool isFalling() const override;

    /** @brief Limpia ambas banderas de flanco. */
    void clearEdge() override;

    /** @brief Devuelve y limpia la bandera de flanco de subida. */
    bool consumeRising() override;

    /** @brief Devuelve y limpia la bandera de flanco de bajada. */
    bool consumeFalling() override;

    /** @brief Reinicia el filtro, el estado estable y las banderas de flanco. */
    void reset() override;

    /** @brief Muestrea el GPIO y actualiza el filtro y las banderas en cada tick. */
    void onTick() override;

    /** @brief Devuelve la última muestra cruda sin filtrar. */
    bool rawRead() const;

    /** @brief Devuelve el contador saturado de ticks consecutivos iguales. */
    uint32_t consecutiveTicks() const;

    /** @brief Conversión explícita al último estado estable. */
    explicit operator bool() const { return _stableState; }

private:
    Core::Interfaces::IGpio& _gpio;
    uint32_t _requiredTicks = 5U;
    uint32_t _consecutiveTicks = 0U;

    bool _hasLastSample = false;
    bool _lastSample = false;

    bool _hasStableState = false;
    bool _stableState = false;

    bool _risingFlag = false;
    bool _fallingFlag = false;
};

} // namespace Lpc845::Components

#endif // COMPONENTS_DIGITALINPUT_DIGITAL_INPUT_HPP_
