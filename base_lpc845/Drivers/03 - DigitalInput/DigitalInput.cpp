
#include "DigitalInput.hpp"
#include "Gpio.hpp" // Ajustar ruta según la estructura final del proyecto.

namespace lpc845 {

DigitalInput::DigitalInput(lpc845::Gpio& gpio,
                           uint32_t debounceTicks,
                           bool initialSampleAsStable)
    : gpio_(gpio)
    , requiredTicks_(debounceTicks) {
    if (initialSampleAsStable) {
        const bool sample = gpio_.read();
        lastSample_ = sample;
        hasLastSample_ = true;
        stableState_ = sample;
        hasStableState_ = true;
        consecutiveTicks_ = (requiredTicks_ == 0) ? 1U : requiredTicks_;
    }
}

void DigitalInput::setDebounceTicks(uint32_t requiredTicks) {
    requiredTicks_ = requiredTicks;
    if (consecutiveTicks_ > requiredTicks_) {
        consecutiveTicks_ = requiredTicks_;
    }
}

uint32_t DigitalInput::getDebounceTicks() const {
    return requiredTicks_;
}

bool DigitalInput::read() const {
    return stableState_;
}

bool DigitalInput::isRising() const {
    return risingFlag_;
}

bool DigitalInput::isFalling() const {
    return fallingFlag_;
}

void DigitalInput::clearEdge() {
    risingFlag_ = false;
    fallingFlag_ = false;
}

bool DigitalInput::consumeRising() {
    const bool wasSet = risingFlag_;
    risingFlag_ = false;
    return wasSet;
}

bool DigitalInput::consumeFalling() {
    const bool wasSet = fallingFlag_;
    fallingFlag_ = false;
    return wasSet;
}

void DigitalInput::reset() {
    consecutiveTicks_ = 0;
    hasLastSample_ = false;
    lastSample_ = false;
    hasStableState_ = false;
    stableState_ = false;
    risingFlag_ = false;
    fallingFlag_ = false;
}

void DigitalInput::onTick() {
    const bool sample = gpio_.read();

    if (!hasLastSample_) {
        lastSample_ = sample;
        hasLastSample_ = true;
        consecutiveTicks_ = 1U;
    } else if (sample == lastSample_) {
        // Satura el contador para evitar desbordamiento en entradas estáticas largas.
        if (consecutiveTicks_ < UINT32_MAX) {
            ++consecutiveTicks_;
        }
    } else {
        lastSample_ = sample;
        consecutiveTicks_ = 1U;
    }

    const uint32_t threshold = (requiredTicks_ == 0) ? 1U : requiredTicks_;

    if (consecutiveTicks_ >= threshold) {
        if (!hasStableState_) {
            stableState_ = lastSample_;
            hasStableState_ = true;
        } else if (lastSample_ != stableState_) {
            const bool previous = stableState_;
            stableState_ = lastSample_;

            // Banderas explícitas: se mantienen hasta clearEdge() o consume*().
            if (!previous && stableState_) {
                risingFlag_ = true;
            } else if (previous && !stableState_) {
                fallingFlag_ = true;
            }
        }
    }
}

bool DigitalInput::rawRead() const {
    return lastSample_;
}

uint32_t DigitalInput::consecutiveTicks() const {
    return consecutiveTicks_;
}

} // namespace LPC845



