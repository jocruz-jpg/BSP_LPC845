#include "DigitalOutput.hpp"
#include "Gpio.hpp"

namespace lpc845 {

DigitalOutput::DigitalOutput(lpc845::Gpio& gpio,
                             bool initialState,
                             uint32_t refreshPeriodTicks)
    : gpio_(gpio)
    , logicalState_(initialState)
    , refreshPeriodTicks_(refreshPeriodTicks) {
    gpio_.write(logicalState_);
}

void DigitalOutput::write(bool value) {
    logicalState_ = value;
    tickAccumulator_ = 0;
    gpio_.write(logicalState_);
}

bool DigitalOutput::read() const {
    return logicalState_;
}

void DigitalOutput::toggle() {
    write(!logicalState_);
}

void DigitalOutput::setRefreshPeriodTicks(uint32_t periodTicks) {
    refreshPeriodTicks_ = periodTicks;
    tickAccumulator_ = 0;
}

uint32_t DigitalOutput::getRefreshPeriodTicks() const {
    return refreshPeriodTicks_;
}

void DigitalOutput::refresh() {
    gpio_.write(logicalState_);
}

void DigitalOutput::onTick() {
    if (refreshPeriodTicks_ == 0) {
        return;
    }

    ++tickAccumulator_;
    if (tickAccumulator_ >= refreshPeriodTicks_) {
        tickAccumulator_ = 0;
        refresh();
    }
}

} // namespace LPC845
