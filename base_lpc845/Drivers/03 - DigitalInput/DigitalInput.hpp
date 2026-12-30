/**
 * @file DigitalInput.hpp
 * @brief Implementación concreta de entrada digital filtrada por ticks para LPC845.
 * @ingroup lpc845
 *
 * Compone una referencia a `lpc845::Gpio` (sin herencia ni memoria dinámica) e
 * implementa `hal::IDigitalInput` y `hal::ITickObserver`.
 * Las banderas de flanco (`isRising()`, `isFalling()`) se disparan solo al cambiar
 * el estado estable y quedan latentes hasta ser consumidas o limpiadas.
 */

#ifndef LPC845_DRIVERS_DIGITAL_INPUT_H
#define LPC845_DRIVERS_DIGITAL_INPUT_H

#include <cstdint>
#include "IDigitalInput.hpp"
#include "ITickObserver.hpp"

namespace lpc845 {
class Gpio; // Declaración adelantada del driver concreto de GPIO del LPC845.
}

namespace lpc845 {

/**
 * @brief Entrada digital con antirrebote por conteo permanente de ticks sucesivos.
 *
 * Notas de uso:
 * - El emisor de ticks (p. ej. dispatcher de SysTick) debe invocar `onTick()`.
 * - Si `onTick()` se despacha desde un contexto distinto al lazo principal (p. ej. ISR),
 *   conviene revisar sincronización sobre las banderas de flanco y el estado estable.
 */
class DigitalInput final : public hal::IDigitalInput,
                           public hal::ITickObserver {
public:
    /**
     * @brief Construye una entrada digital sobre un `lpc845::Gpio` ya cableado.
     * @param gpio Referencia al GPIO del LPC845 (debe sobrevivir a esta instancia).
     * @param debounceTicks Cantidad de ticks sucesivos iguales para aceptar un cambio.
     * @param initialSampleAsStable Si es `true`, inicializa el estado estable con la
     *        primera lectura; si es `false`, espera `debounceTicks` para estabilizar.
     */
    explicit DigitalInput(lpc845::Gpio& gpio,
                          uint32_t debounceTicks = 5,
                          bool initialSampleAsStable = false);

    ~DigitalInput() override = default;

    DigitalInput(const DigitalInput&) = delete;
    DigitalInput& operator=(const DigitalInput&) = delete;

    // --- IDigitalInput ---
    void setDebounceTicks(uint32_t requiredTicks) override;
    uint32_t getDebounceTicks() const override;
    bool read() const override;
    bool isRising() const override;
    bool isFalling() const override;
    void clearEdge() override;
    bool consumeRising() override;
    bool consumeFalling() override;
    void reset() override;

    // --- ITickObserver ---
    void onTick() override;

    /**
     * @brief Devuelve la última muestra cruda leída del GPIO (sin filtrar).
     */
    bool rawRead() const;

    /**
     * @brief Devuelve el contador actual de ticks consecutivos iguales (saturado).
     */
    uint32_t consecutiveTicks() const;

private:
    lpc845::Gpio& gpio_;
    uint32_t requiredTicks_{5};
    uint32_t consecutiveTicks_{0};

    bool hasLastSample_{false};
    bool lastSample_{false};

    bool hasStableState_{false};
    bool stableState_{false};

    bool risingFlag_{false};
    bool fallingFlag_{false};
};

} // namespace LPC845

#endif // LPC845_DRIVERS_DIGITAL_INPUT_H
