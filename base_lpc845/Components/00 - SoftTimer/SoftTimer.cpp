/**
 * @file SoftTimer.cpp
 */

#include "SoftTimer.hpp"

namespace Lpc845::Components {

bool SoftTimer::configure(uint32_t periodTicks, Mode mode) {
    if (periodTicks == 0U) {
        return false;
    }

    _periodTicks = periodTicks;
    _mode = mode;

    if (_state != State::Running) {
        _remainingTicks = _periodTicks;
        _state = State::Idle;
    }
    return true;
}

void SoftTimer::setCallback(Callback callback, void* context) {
    _callback = callback;
    _context = context;
}

void SoftTimer::start() {
    if (_periodTicks == 0U) {
        return;
    }
    if (_remainingTicks == 0U) {
        _remainingTicks = _periodTicks;
    }
    _state = State::Running;
}

void SoftTimer::stop() {
    if (_state == State::Running) {
        _state = State::Idle;
    }
}

void SoftTimer::reset() {
    if (_periodTicks == 0U) {
        return;
    }
    _remainingTicks = _periodTicks;
    _state = State::Running;
}

bool SoftTimer::isRunning() const {
    return _state == State::Running;
}

bool SoftTimer::isExpired() const {
    return _state == State::Expired;
}

void SoftTimer::clearExpired() {
    if (_state == State::Expired) {
        _state = State::Idle;
    }
}

uint32_t SoftTimer::getPeriodTicks() const {
    return _periodTicks;
}

uint32_t SoftTimer::getRemainingTicks() const {
    return _remainingTicks;
}

void SoftTimer::invokeCallback() {
    if (_callback != nullptr) {
        _callback(_context);
    }
}

void SoftTimer::advanceTick() {
    switch (_state) {
        case State::Idle:
        case State::Expired:
            return;

        case State::Running:
            if (_remainingTicks > 1U) {
                --_remainingTicks;
                return;
            }

            _remainingTicks = 0U;

            // Recargar antes de notificar para que el callback vea el nuevo estado.
            if (_mode == Mode::Periodic) {
                _remainingTicks = _periodTicks;
                _state = State::Running;
                invokeCallback();
            } else {
                _state = State::Expired;
                invokeCallback();
            }
            return;
    }
}

} // namespace Lpc845::Components
