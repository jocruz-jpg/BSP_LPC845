/**
 * @file SoftTimerManager.cpp
 */

#include "SoftTimerManager.hpp"
#include "../00 - SoftTimer/SoftTimer.hpp"

namespace Lpc845::Components {

bool SoftTimerManager::registerTimer(SoftTimer* timer) {
    if (timer == nullptr) {
        return false;
    }

    std::size_t freeSlot = kMaxTimers;
    for (std::size_t i = 0U; i < kMaxTimers; ++i) {
        if (_timers[i] == timer) {
            return false;
        }
        if (_timers[i] == nullptr && freeSlot == kMaxTimers) {
            freeSlot = i;
        }
    }

    if (freeSlot == kMaxTimers) {
        return false;
    }

    _timers[freeSlot] = timer;
    return true;
}

bool SoftTimerManager::unregisterTimer(SoftTimer* timer) {
    if (timer == nullptr) {
        return false;
    }

    for (std::size_t i = 0U; i < kMaxTimers; ++i) {
        if (_timers[i] == timer) {
            _timers[i] = nullptr;
            return true;
        }
    }
    return false;
}

void SoftTimerManager::onTick() {
    for (std::size_t i = 0U; i < kMaxTimers; ++i) {
        if (_timers[i] != nullptr) {
            _timers[i]->advanceTick();
        }
    }
}

} // namespace Lpc845::Components
