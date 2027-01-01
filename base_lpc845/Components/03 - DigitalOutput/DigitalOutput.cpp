/**
 * @file DigitalOutput.cpp
 */

#include "DigitalOutput.hpp"
#include "IGpio.hpp"

namespace Lpc845::Components {

DigitalOutput::DigitalOutput(Core::Interfaces::IGpio& gpio,
                             bool initialState,
                             uint32_t refreshPeriodTicks)
    : _gpio(gpio),
      _logicalState(initialState),
      _refreshPeriodTicks(refreshPeriodTicks) {
    _gpio.write(_logicalState);
}

void DigitalOutput::write(bool value) {
    _logicalState = value;
    _tickAccumulator = 0U;
    _gpio.write(_logicalState);
}

bool DigitalOutput::read() const {
    return _logicalState;
}

void DigitalOutput::toggle() {
    write(!_logicalState);
}

void DigitalOutput::setRefreshPeriodTicks(uint32_t periodTicks) {
    _refreshPeriodTicks = periodTicks;
    _tickAccumulator = 0U;
}

uint32_t DigitalOutput::getRefreshPeriodTicks() const {
    return _refreshPeriodTicks;
}

void DigitalOutput::refresh() {
    _gpio.write(_logicalState);
}

void DigitalOutput::onTick() {
    if (_refreshPeriodTicks == 0U) {
        return;
    }

    ++_tickAccumulator;
    if (_tickAccumulator >= _refreshPeriodTicks) {
        _tickAccumulator = 0U;
        refresh();
    }
}

} // namespace Lpc845::Components
