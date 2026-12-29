/**
 * @file SoftTimerManager.hpp
 * @brief Gestor estático de SoftTimer que implementa ITickObserver.
 * @date 2026-DIC-29
 * @ingroup Core
 */

#ifndef CORE_SOFT_TIMER_MANAGER_HPP_
#define CORE_SOFT_TIMER_MANAGER_HPP_

#include <cstddef>

#include "ITickObserver.hpp"

namespace lpc845 {

class SoftTimer;

/**
 * @brief Avanza una tabla fija de SoftTimer en cada tick despachado.
 */
class SoftTimerManager final : public Core::Interfaces::ITickObserver {
public:
    static constexpr std::size_t MAX_TIMERS = 32U;

    SoftTimerManager() = default;
    ~SoftTimerManager() override = default;

    bool registerTimer(SoftTimer* timer);
    bool unregisterTimer(SoftTimer* timer);

    // --- Core::Interfaces::ITickObserver ---
    void onTick() override;

private:
    SoftTimer* timers_[MAX_TIMERS]{};
};

} // namespace lpc845

#endif // CORE_SOFT_TIMER_MANAGER_H
