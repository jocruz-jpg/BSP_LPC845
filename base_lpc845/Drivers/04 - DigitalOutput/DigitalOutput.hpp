/**
 * @file DigitalOutput.h
 * @brief Implementación concreta de salida digital con refresco periódico para LPC845.
 * @ingroup LPC845Drivers
 *
 * Compone una referencia a `lpc845::Gpio` e implementa `hal::IDigitalOutput`
 * y `Core::Interfaces::ITickObserver` para reenviar periódicamente el último estado
 * lógico cargado sin arrastrar un `SoftTimer` completo.
 */

#ifndef LPC845_DRIVERS_DIGITAL_OUTPUT_H
#define LPC845_DRIVERS_DIGITAL_OUTPUT_H

#include <cstdint>
#include "IDigitalOutput.hpp"
#include "ITickObserver.hpp"

namespace lpc845 {
class Gpio; // Declaración adelantada del driver concreto de GPIO del LPC845.
}

namespace lpc845{

/**
 * @brief Salida digital lógica con refuerzo periódico basado en divisor de ticks.
 */
class DigitalOutput final : public hal::IDigitalOutput,
                            public hal::ITickObserver {
public:
    /**
     * @brief Construye una salida digital sobre un `lpc845::Gpio` ya cableado.
     * @param gpio Referencia al GPIO del LPC845 (debe sobrevivir a esta instancia).
     * @param initialState Estado lógico inicial.
     * @param refreshPeriodTicks Período de refresco en ticks (0 = deshabilitado).
     */
    explicit DigitalOutput(lpc845::Gpio& gpio,
                           bool initialState = false,
                           uint32_t refreshPeriodTicks = 0);

    ~DigitalOutput() override = default;

    DigitalOutput(const DigitalOutput&) = delete;
    DigitalOutput& operator=(const DigitalOutput&) = delete;

    // --- IDigitalOutput ---
    void write(bool value) override;
    bool read() const override;
    void toggle() override;
    void setRefreshPeriodTicks(uint32_t periodTicks) override;
    uint32_t getRefreshPeriodTicks() const override;
    void refresh() override;

    // Reexpone operator= de la interfaz para mantener comodidad en el tipo concreto.
    using IDigitalOutput::operator=;

    // --- ITickObserver ---
    void onTick() override;

private:
    lpc845::Gpio& gpio_;
    bool logicalState_{false};
    uint32_t refreshPeriodTicks_{0};
    uint32_t tickAccumulator_{0};
};

} // namespace LPC845

#endif // LPC845_DRIVERS_DIGITAL_OUTPUT_H
