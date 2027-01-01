/**
 * @file SysTickSource.hpp
 * @brief Fuente de ticks hardware basada en el SysTick del Cortex-M0+ (LPC845).
 * @date 2026_dec_29
 */

#ifndef FIRMWARE_SYSTICK_SOURCE_HPP_
#define FIRMWARE_SYSTICK_SOURCE_HPP_

#include <cstddef>
#include <cstdint>
#include "ITickObserver.hpp"
#include "ITickSource.hpp"

namespace Lpc845::Firmware {

/**
 * @brief Singleton de `Core::Interfaces::ITickSource` con despacho diferido por lotes.
 *
 * `SysTick_Handler` solo incrementa contadores atómicos/protegidos; el recorrido de
 * observadores se ejecuta en el lazo principal mediante `dispatchPendingTicks()`.
 */
class SysTickSource final : public Core::Interfaces::ITickSource {
public:
    /** @brief Capacidad máxima de observadores en tabla estática. */
    static constexpr std::size_t kMaxObservers = 16U;

    /** @brief Valor máximo de recarga del contador de 24 bits (`SYST_RVR`). */
    static constexpr uint32_t kMaxReloadValue = 0x00FFFFFFUL;

    /** @brief Fuente de reloj del SysTick (`SYST_CSR.CLKSOURCE`). */
    enum class ClockSource : uint8_t {
        ProcessorClock,
        ProcessorClockDiv2
    };

    /** @brief Obtiene la instancia única (Singleton de Meyers). */
    static SysTickSource& instance();

    SysTickSource(const SysTickSource&) = delete;
    SysTickSource& operator=(const SysTickSource&) = delete;
    SysTickSource(SysTickSource&&) = delete;
    SysTickSource& operator=(SysTickSource&&) = delete;

    /**
     * @brief Inicializa y arranca el SysTick para el período indicado.
     * @param tickPeriodUs Período deseado en microsegundos (mayor que 0).
     * @param cpuClockHz Frecuencia del núcleo en Hz (mayor que 0).
     * @param clockSource Selección de reloj (`ProcessorClock` o `ProcessorClockDiv2`).
     * @return `true` si el valor de recarga cabe en 24 bits y se habilitó el hardware.
     */
    bool init(uint32_t tickPeriodUs,
              uint32_t cpuClockHz,
              ClockSource clockSource = ClockSource::ProcessorClock);

    /** @brief Habilita la emisión de ticks conservando contadores y observadores. */
    void enable();

    /** @brief Deshabilita la emisión de ticks conservando contadores y observadores. */
    void disable();

    /**
     * @brief Drena ticks acumulados y notifica a los observadores registrados.
     * @param maxBatch Máximo de ticks a despachar en esta llamada (`0` = sin límite).
     * @return Cantidad de ticks despachados en el lote.
     */
    uint32_t dispatchPendingTicks(uint32_t maxBatch = 0U);

    /** @brief Total acumulado de ticks producidos por la ISR. */
    uint32_t getTotalTicks() const;

    /** @brief Ticks pendientes de despacho en este instante. */
    uint32_t getPendingTicks() const;

    /** @brief Ticks excedentes truncados por `maxBatch` en el último recorte. */
    uint32_t getDroppedBatchTicks() const;

    /** @brief Registra un observador de ticks sin memoria dinámica. */
    bool subscribe(Core::Interfaces::ITickObserver* observer) override;

    /** @brief Desuscribe un observador previamente registrado. */
    bool unsubscribe(Core::Interfaces::ITickObserver* observer) override;

    /** @brief Devuelve el período configurado en microsegundos. */
    uint32_t getTickPeriodUs() const override;

    /** @brief Indica si el SysTick está activo. */
    bool isTickActive() const override;

    /**
     * @brief Manejador invocado por `SysTick_Handler`.
     * @note Seguro para ISR: no bloquea ni reserva memoria.
     */
    void handleInterrupt();

private:
    SysTickSource() = default;
    ~SysTickSource() override = default;

    Core::Interfaces::ITickObserver* _observers[kMaxObservers]{};
    uint32_t _tickPeriodUs = 0U;
    volatile uint32_t _pendingTicks = 0U;
    volatile uint32_t _totalTicks = 0U;
    uint32_t _droppedBatchTicks = 0U;
    bool _initialized = false;
    bool _active = false;
};

} // namespace Lpc845::Firmware

extern "C" void SysTick_Handler(void);

#endif // FIRMWARE_SYSTICK_SOURCE_HPP_
// Ejemplo de uso
// Firmware::SysTickSource& ticks = Firmware::SysTickSource::instance();
// ticks.init(1000U, SystemCoreClock); // 1 ms
// ticks.subscribe(&softTimerManager);
//
// while (true) {
//     ticks.dispatchPendingTicks(16U); // Drena hasta 16 ticks por vuelta.
//     // ... resto del loop / FSM ...
// }
