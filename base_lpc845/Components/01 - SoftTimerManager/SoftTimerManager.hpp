/**
 * @file SoftTimerManager.hpp
 * @brief Gestor estático de `SoftTimer` que implementa `Core::Interfaces::ITickObserver`.
 * @date 2026-DEC-29
 */

#ifndef COMPONENTS_SOFTTIMERMANAGER_SOFT_TIMER_MANAGER_HPP_
#define COMPONENTS_SOFTTIMERMANAGER_SOFT_TIMER_MANAGER_HPP_

#include <cstddef>
#include "ITickObserver.hpp"

namespace Lpc845::Components {

class SoftTimer;

/**
 * @brief Avanza una tabla fija de `SoftTimer` en cada tick recibido.
 */
class SoftTimerManager final : public Core::Interfaces::ITickObserver {
public:
    static constexpr std::size_t kMaxTimers = 32U;

    SoftTimerManager() = default;
    ~SoftTimerManager() override = default;

    /** @brief Registra un temporizador si hay lugar y no está duplicado. */
    bool registerTimer(SoftTimer* timer);

    /** @brief Elimina un temporizador previamente registrado. */
    bool unregisterTimer(SoftTimer* timer);

    /** @brief Avanza todos los temporizadores registrados en un tick. */
    void onTick() override;

private:
    SoftTimer* _timers[kMaxTimers]{};
};

} // namespace Lpc845::Components

#endif // COMPONENTS_SOFTTIMERMANAGER_SOFT_TIMER_MANAGER_HPP_
