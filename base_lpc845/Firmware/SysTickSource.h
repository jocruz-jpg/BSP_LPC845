/**
 * @file SysTickSource.h
 * @brief Implementación Singleton de ITickSource sobre el SysTick del Cortex-M0+ (LPC845).
 * @date 2026-DIC-29
 * @ingroup Firmware
 */

#ifndef FIRMWARE_SYSTICK_SOURCE_H
#define FIRMWARE_SYSTICK_SOURCE_H

#include <cstddef>
#include <cstdint>

#include "ITickObserver.hpp"
#include "ITickSource.hpp"

namespace Firmware {

/**
 * @brief Fuente de ticks hardware basada en el temporizador SysTick (despacho diferido).
 *
 * La ISR (`SysTick_Handler`) solo acumula ticks pendientes y el contador monotónico.
 * El recorrido de observadores (`ITickObserver::onTick()`) se ejecuta en contexto de
 * hilo principal mediante `dispatchPendingTicks()`, manteniendo la interrupción corta
 * y determinista.
 *
 * @note Capacidad estática sin memoria dinámica (`MAX_OBSERVERS`).
 */
class SysTickSource final : public Core::Interfaces::ITickSource {
public:
    /** @brief Cantidad máxima de observadores simultáneos (tabla estática). */
    static constexpr std::size_t MAX_OBSERVERS = 16U;

    /** @brief Valor máximo de recarga del contador de 24 bits (SYST_RVR). */
    static constexpr uint32_t MAX_RELOAD_VALUE = 0x00FFFFFFUL;

    /** @brief Fuente de reloj del SysTick en Cortex-M0+ (SYST_CSR.CLKSOURCE). */
    enum class ClockSource : uint8_t {
        ProcessorClock,       /**< Reloj del núcleo (CLKSOURCE = 1). */
        ProcessorClockDiv2    /**< Reloj del núcleo / 2 (CLKSOURCE = 0). */
    };

    /**
     * @brief Obtiene la instancia única (Singleton de Meyers).
     */
    static SysTickSource& instance();

    SysTickSource(const SysTickSource&) = delete;
    SysTickSource& operator=(const SysTickSource&) = delete;
    SysTickSource(SysTickSource&&) = delete;
    SysTickSource& operator=(SysTickSource&&) = delete;

    /**
     * @brief Inicializa y arranca el SysTick con período explícito.
     *
     * @param tickPeriodUs Período deseado por tick en microsegundos (> 0).
     * @param cpuClockHz   Frecuencia del reloj del núcleo en Hz (> 0).
     * @param clockSource  Selector de reloj (CPU o CPU/2).
     * @return true si el valor de recarga cabe en 24 bits y se habilitó el SysTick;
     *         false en caso contrario.
     */
    bool init(uint32_t tickPeriodUs,
              uint32_t cpuClockHz,
              ClockSource clockSource = ClockSource::ProcessorClock);

    /** @brief Habilita la emisión de ticks (ENABLE + TICKINT). */
    void enable();

    /** @brief Deshabilita la emisión de ticks (conserva tabla y contadores). */
    void disable();

    /**
     * @brief Drena los ticks acumulados por la ISR y notifica a los observadores.
     *
     * @param maxBatch Límite máximo de ticks a despachar en una llamada
     *                 (0 = sin límite explícito, drena todo el lote actual).
     * @return Cantidad de ticks efectivamente despachados.
     */
    uint32_t dispatchPendingTicks(uint32_t maxBatch = 0U);

    /** @brief Devuelve el contador monotónico total de ticks generados por la ISR. */
    uint32_t getTotalTicks() const;

    /** @brief Devuelve los ticks pendientes de despacho en este instante. */
    uint32_t getPendingTicks() const;

    /** @brief Devuelve cuántos ticks se truncaron por `maxBatch` (diagnóstico). */
    uint32_t getDroppedBatchTicks() const;

    // --- Core::Interfaces::ITickSource ---
    bool subscribe(Core::Interfaces::ITickObserver* observer) override;
    bool unsubscribe(Core::Interfaces::ITickObserver* observer) override;
    uint32_t getTickPeriodUs() const override;
    bool isTickActive() const override;

    /**
     * @brief Manejador de interrupción invocado desde `SysTick_Handler` (extern "C").
     * @internal
     */
    void handleInterrupt();

private:
    SysTickSource() = default;
    ~SysTickSource() override = default;

    Core::Interfaces::ITickObserver* observers_[MAX_OBSERVERS]{};
    uint32_t tickPeriodUs_ = 0U;
    volatile uint32_t pendingTicks_ = 0U;
    volatile uint32_t totalTicks_ = 0U;
    uint32_t droppedBatchTicks_ = 0U;
    bool initialized_ = false;
    bool active_ = false;
};

} // namespace Firmware

extern "C" void SysTick_Handler(void);

#endif // FIRMWARE_SYSTICK_SOURCE_H
// Ejemplo de uso
// Firmware::SysTickSource& ticks = Firmware::SysTickSource::instance();
// ticks.init(1000U, SystemCoreClock); // 1 ms
// ticks.subscribe(&softTimerManager);
//
// while (true) {
//     ticks.dispatchPendingTicks(16U); // Drena hasta 16 ticks por vuelta.
//     // ... resto del loop / FSM ...
// }
