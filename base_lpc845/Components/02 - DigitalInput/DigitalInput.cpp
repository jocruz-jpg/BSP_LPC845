/**
 * @file DigitalInput.cpp
 */

#include "DigitalInput.hpp"
#include "IGpio.hpp"

namespace Lpc845::Components {

DigitalInput::DigitalInput(Core::Interfaces::IGpio& gpio,
                           uint32_t debounceTicks,
                           bool initialSampleAsStable)
    : _gpio(gpio),
      _requiredTicks(debounceTicks) {
    if (initialSampleAsStable) {
        const bool sample = _gpio.read();
        _lastSample = sample;
        _hasLastSample = true;
        _stableState = sample;
        _hasStableState = true;
        _consecutiveTicks = (_requiredTicks == 0U) ? 1U : _requiredTicks;
    }
}

void DigitalInput::setDebounceTicks(uint32_t requiredTicks) {
    _requiredTicks = requiredTicks;
    if (_consecutiveTicks > _requiredTicks) {
        _consecutiveTicks = _requiredTicks;
    }
}

uint32_t DigitalInput::getDebounceTicks() const {
    return _requiredTicks;
}

bool DigitalInput::read() const {
    return _stableState;
}

bool DigitalInput::isRising() const {
    return _risingFlag;
}

bool DigitalInput::isFalling() const {
    return _fallingFlag;
}

void DigitalInput::clearEdge() {
    _risingFlag = false;
    _fallingFlag = false;
}

bool DigitalInput::consumeRising() {
    const bool wasSet = _risingFlag;
    _risingFlag = false;
    return wasSet;
}

bool DigitalInput::consumeFalling() {
    const bool wasSet = _fallingFlag;
    _fallingFlag = false;
    return wasSet;
}

void DigitalInput::reset() {
    _consecutiveTicks = 0U;
    _hasLastSample = false;
    _lastSample = false;
    _hasStableState = false;
    _stableState = false;
    _risingFlag = false;
    _fallingFlag = false;
}

void DigitalInput::onTick() {
    const bool sample = _gpio.read();

    if (!_hasLastSample) {
        _lastSample = sample;
        _hasLastSample = true;
        _consecutiveTicks = 1U;
    } else if (sample == _lastSample) {
        // Saturación para evitar desbordamiento en entradas estáticas prolongadas.
        if (_consecutiveTicks < UINT32_MAX) {
            ++_consecutiveTicks;
        }
    } else {
        _lastSample = sample;
        _consecutiveTicks = 1U;
    }

    const uint32_t threshold = (_requiredTicks == 0U) ? 1U : _requiredTicks;

    if (_consecutiveTicks >= threshold) {
        if (!_hasStableState) {
            _stableState = _lastSample;
            _hasStableState = true;
        } else if (_lastSample != _stableState) {
            const bool previous = _stableState;
            _stableState = _lastSample;

            if (!previous && _stableState) {
                _risingFlag = true;
            } else if (previous && !_stableState) {
                _fallingFlag = true;
            }
        }
    }
}

bool DigitalInput::rawRead() const {
    return _lastSample;
}

uint32_t DigitalInput::consecutiveTicks() const {
    return _consecutiveTicks;
}

} // namespace Lpc845::Components
