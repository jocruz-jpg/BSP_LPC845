/**
 * @file SoftTimer.hpp
 * @brief Temporizador de software con máquina de estados y Callback (Strategy) sin memoria dinámica.
 * @date 2026-DIC-29
 * @ingroup Core
 */

#ifndef SOFT_TIMER_HPP
#define SOFT_TIMER_HPP

#include <cstdint>

#include "ISoftTimer.hpp"

namespace lpc845 {

/**
 * @brief Implementación concreta de ISoftTimer basada en estados explícitos.
 *
 * Estados:
 * - `Idle`    : detenido y sin expirar (o expirado tras `OneShot` si se consulta `isExpired()`).
 * - `Running` : descontando `remainingTicks_` ante cada `advanceTick()`.
 * - `Expired` : alcanzó 0 ticks (en `Periodic` se recarga y vuelve a `Running` tras notificar).
 */
class SoftTimer final : public Core::Interfaces::ISoftTimer {
public:
    /** @brief Estado interno legible de un saque. */
    enum class State : uint8_t {
        Idle,
        Running,
        Expired
    };

    SoftTimer() = default;
    ~SoftTimer() override = default;

    // --- Core::Interfaces::ISoftTimer ---
    bool configure(uint32_t periodTicks, Mode mode) override;
    void setCallback(Callback callback, void* context = nullptr) override;
    void start() override;
    void stop() override;
    void reset() override;
    bool isRunning() const override;
    bool isExpired() const override;
    void clearExpired() override;
    uint32_t getPeriodTicks() const override;
    uint32_t getRemainingTicks() const override;

    /**
     * @brief Avanza el temporizador en un tick (invocado por SoftTimerManager).
     */
    void advanceTick();

    /** @brief Consulta el estado actual de la máquina de estados. */
    State getState() const { return state_; }

private:
    void invokeCallback();

    State state_ = State::Idle;
    Mode mode_ = Mode::OneShot;
    uint32_t periodTicks_ = 0U;
    uint32_t remainingTicks_ = 0U;
    Callback callback_ = nullptr;
    void* context_ = nullptr;
};

} // namespace lpc845

#endif // CORE_SOFT_TIMER_H
