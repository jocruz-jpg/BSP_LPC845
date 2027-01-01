/**
 * @file DigitalOutput.hpp
 * @brief Salida digital con refresco periódico por ticks sobre `Core::Interfaces::IGpio`.
 */

#ifndef COMPONENTS_DIGITALOUTPUT_DIGITAL_OUTPUT_HPP_
#define COMPONENTS_DIGITALOUTPUT_DIGITAL_OUTPUT_HPP_

#include <cstdint>
#include "IDigitalOutput.hpp"
#include "ITickObserver.hpp"

namespace Core::Interfaces {
class IGpio;
} // namespace Core::Interfaces

namespace Lpc845::Components {

/**
 * @brief Implementación de salida digital con refuerzo periódico basado en divisor de ticks.
 *
 * Reenvía periódicamente el último estado lógico cargado sin depender de `SoftTimer`
 * ni realizar memoria dinámica.
 */
class DigitalOutput final : public Core::Interfaces::IDigitalOutput,
                            public Core::Interfaces::ITickObserver {
public:
    /**
     * @brief Construye una salida digital sobre un `IGpio` ya inicializado.
     * @param gpio Referencia al GPIO subyacente (debe superar el ciclo de vida de esta instancia).
     * @param initialState Estado lógico inicial.
     * @param refreshPeriodTicks Período de refresco en ticks (`0` = deshabilitado).
     */
    explicit DigitalOutput(Core::Interfaces::IGpio& gpio,
                           bool initialState = false,
                           uint32_t refreshPeriodTicks = 0U);

    ~DigitalOutput() override = default;

    DigitalOutput(const DigitalOutput&) = delete;
    DigitalOutput& operator=(const DigitalOutput&) = delete;

    /** @brief Escribe el estado lógico y reinicia el acumulador de refresco. */
    void write(bool value) override;

    /** @brief Devuelve el último estado lógico escrito. */
    bool read() const override;

    /** @brief Invierte el estado lógico actual. */
    void toggle() override;

    /** @brief Configura el período de refresco en ticks (`0` deshabilita). */
    void setRefreshPeriodTicks(uint32_t periodTicks) override;

    /** @brief Devuelve el período de refresco configurado en ticks. */
    uint32_t getRefreshPeriodTicks() const override;

    /** @brief Reenvía inmediatamente el último estado lógico al GPIO. */
    void refresh() override;

    using IDigitalOutput::operator=;

    /** @brief Avanza el divisor de ticks y refresca la salida si corresponde. */
    void onTick() override;

private:
    Core::Interfaces::IGpio& _gpio;
    bool _logicalState = false;
    uint32_t _refreshPeriodTicks = 0U;
    uint32_t _tickAccumulator = 0U;
};

} // namespace Lpc845::Components

#endif // COMPONENTS_DIGITALOUTPUT_DIGITAL_OUTPUT_HPP_
