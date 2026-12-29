/**
 * @file SoftTimer.cpp
 * @brief Implementación de Core::SoftTimer.
 * @date 2026-DIC-29
 * @ingroup Core
 */

#include "SoftTimer.hpp"

namespace lpc845 {

bool SoftTimer::configure(uint32_t periodTicks, Mode mode) {
    if (periodTicks == 0U) {
        return false;
    }

    periodTicks_ = periodTicks;
    mode_ = mode;

    if (state_ != State::Running) {
        remainingTicks_ = periodTicks_;
        state_ = State::Idle;
    }
    return true;
}

void SoftTimer::setCallback(Callback callback, void* context) {
    callback_ = callback;
    context_ = context;
}

void SoftTimer::start() {
    if (periodTicks_ == 0U) {
        return;
    }
    if (remainingTicks_ == 0U) {
        remainingTicks_ = periodTicks_;
    }
    state_ = State::Running;
}

void SoftTimer::stop() {
    if (state_ == State::Running) {
        state_ = State::Idle;
    }
}

void SoftTimer::reset() {
    if (periodTicks_ == 0U) {
        return;
    }
    remainingTicks_ = periodTicks_;
    state_ = State::Running;
}

bool SoftTimer::isRunning() const {
    return state_ == State::Running;
}

bool SoftTimer::isExpired() const {
    return state_ == State::Expired;
}

void SoftTimer::clearExpired() {
    if (state_ == State::Expired) {
        state_ = State::Idle;
    }
}

uint32_t SoftTimer::getPeriodTicks() const {
    return periodTicks_;
}

uint32_t SoftTimer::getRemainingTicks() const {
    return remainingTicks_;
}

void SoftTimer::invokeCallback() {
    if (callback_ != nullptr) {
        callback_(context_);
    }
}

void SoftTimer::advanceTick() {
    switch (state_) {
        case State::Idle:
        case State::Expired:
            return;

        case State::Running:
            if (remainingTicks_ > 1U) {
                --remainingTicks_;
                return;
            }

            // Vencimiento en este tick.
            remainingTicks_ = 0U;

            if (mode_ == Mode::Periodic) {
                remainingTicks_ = periodTicks_;
                state_ = State::Running;
                invokeCallback();
            } else {
                state_ = State::Expired;
                invokeCallback();
            }
            return;
    }
}

} // namespace lpc845
