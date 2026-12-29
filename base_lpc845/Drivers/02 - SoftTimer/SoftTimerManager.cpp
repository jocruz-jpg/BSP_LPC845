/**
 * @file SoftTimerManager.cpp
 * @brief Implementación de Core::SoftTimerManager.
 * @ingroup Core
 */

#include "SoftTimerManager.hpp"
#include "SoftTimer.hpp"

namespace lpc845 {

bool SoftTimerManager::registerTimer(SoftTimer* timer) {
    if (timer == nullptr) {
        return false;
    }

    std::size_t freeSlot = MAX_TIMERS;
    for (std::size_t i = 0U; i < MAX_TIMERS; ++i) {
        if (timers_[i] == timer) {
            return false;
        }
        if (timers_[i] == nullptr && freeSlot == MAX_TIMERS) {
            freeSlot = i;
        }
    }

    if (freeSlot == MAX_TIMERS) {
        return false;
    }

    timers_[freeSlot] = timer;
    return true;
}

bool SoftTimerManager::unregisterTimer(SoftTimer* timer) {
    if (timer == nullptr) {
        return false;
    }

    for (std::size_t i = 0U; i < MAX_TIMERS; ++i) {
        if (timers_[i] == timer) {
            timers_[i] = nullptr;
            return true;
        }
    }
    return false;
}

void SoftTimerManager::onTick() {
    for (std::size_t i = 0U; i < MAX_TIMERS; ++i) {
        if (timers_[i] != nullptr) {
            timers_[i]->advanceTick();
        }
    }
}

} // namespace lpc845
