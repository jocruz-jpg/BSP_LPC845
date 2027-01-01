/**
 * @file SoftTimer.hpp
 * @brief Temporizador de software con máquina de estados y callback sin memoria dinámica.
 * @date 2026_DEC_29
 */

#ifndef COMPONENTS_SOFTTIMER_SOFT_TIMER_HPP_
#define COMPONENTS_SOFTTIMER_SOFT_TIMER_HPP_

#include <cstdint>
#include "ISoftTimer.hpp"

namespace Lpc845::Components {

/**
 * @brief Implementación concreta de `Core::Interfaces::ISoftTimer` basada en estados explícitos.
 */
class SoftTimer final : public Core::Interfaces::ISoftTimer {
public:
    /** @brief Estados internos del temporizador. */
    enum class State : uint8_t {
        Idle,
        Running,
        Expired
    };

    SoftTimer() = default;
    ~SoftTimer() override = default;

    /** @brief Configura período en ticks y modo de operación. */
    bool configure(uint32_t periodTicks, Mode mode) override;

    /** @brief Asigna el callback y su contexto de usuario. */
    void setCallback(Callback callback, void* context = nullptr) override;

    /** @brief Inicia o reanuda el conteo. */
    void start() override;

    /** @brief Detiene el conteo conservando el estado actual si no está corriendo. */
    void stop() override;

    /** @brief Reinicia el contador al período configurado y activa el timer. */
    void reset() override;

    /** @brief Indica si el temporizador está activo. */
    bool isRunning() const override;

    /** @brief Indica si un temporizador `OneShot` venció. */
    bool isExpired() const override;

    /** @brief Limpia la condición de expirado pasando a `Idle`. */
    void clearExpired() override;

    /** @brief Devuelve el período configurado en ticks. */
    uint32_t getPeriodTicks() const override;

    /** @brief Devuelve los ticks restantes para el próximo vencimiento. */
    uint32_t getRemainingTicks() const override;

    /**
     * @brief Avanza el temporizador en un tick.
     * @note Invocado por `SoftTimerManager`; mantener el callback corto si el tick corre en ISR.
     */
    void advanceTick();

    /** @brief Consulta el estado actual de la máquina de estados. */
    State getState() const { return _state; }

private:
    State _state = State::Idle;
    Mode _mode = Mode::OneShot;
    uint32_t _periodTicks = 0U;
    uint32_t _remainingTicks = 0U;
    Callback _callback = nullptr;
    void* _context = nullptr;

    void invokeCallback();
};

} // namespace Lpc845::Components

#endif // COMPONENTS_SOFTTIMER_SOFT_TIMER_HPP_
