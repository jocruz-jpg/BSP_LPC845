/**
 * @file ExternalInterrupt.cpp
 */

#include "ExternalInterrupt.hpp"

namespace Lpc845::Drivers {

namespace {

constexpr uint32_t kSysconGpioIntMask = (1UL << SYSCON_SYSAHBCLKCTRL0_GPIO_INT_SHIFT);

} // namespace

ExternalInterrupt* ExternalInterrupt::_instances[kMaxChannels]{};

ExternalInterrupt::ExternalInterrupt(Port port,
                                     uint8_t pin,
                                     uint8_t channel,
                                     TriggerMode mode)
    : Firmware::LPC845Pin(port, pin),
      _channel(channel),
      _mode(mode) {
    if (!isValid() || _channel >= kMaxChannels) {
        return;
    }

    _instances[_channel] = this;
    initPintHardware();
    configure(_mode);
}

ExternalInterrupt::~ExternalInterrupt() {
    if (_channel < kMaxChannels) {
        disable();
        if (_instances[_channel] == this) {
            _instances[_channel] = nullptr;
        }
    }
}

void ExternalInterrupt::initPintHardware() {
    SYSCON->SYSAHBCLKCTRL0 |= kSysconGpioIntMask;

    const uint32_t portNum = static_cast<uint32_t>(getPort());
    const uint32_t pinNum = static_cast<uint32_t>(getPin());
    SYSCON->PINTSEL[_channel] = (portNum * 32U) + pinNum;
}

Firmware::IrqnType ExternalInterrupt::getIrqn() const {
    return static_cast<Firmware::IrqnType>(Firmware::kPinInt0Irqn + _channel);
}

bool ExternalInterrupt::configure(TriggerMode mode) {
    if (!isValid() || _channel >= kMaxChannels) {
        return false;
    }

    const uint32_t mask = (1UL << _channel);
    _mode = mode;

    // Deshabilitar antes de cambiar sensibilidad.
    PINT->CIENR = mask;
    PINT->CIENF = mask;

    switch (_mode) {
        case TriggerMode::RisingEdge:
            PINT->ISEL &= ~mask;
            PINT->SIENR = mask;
            break;

        case TriggerMode::FallingEdge:
            PINT->ISEL &= ~mask;
            PINT->SIENF = mask;
            break;

        case TriggerMode::BothEdges:
            PINT->ISEL &= ~mask;
            PINT->SIENR = mask;
            PINT->SIENF = mask;
            break;

        case TriggerMode::HighLevel:
            PINT->ISEL |= mask;
            PINT->SIENF = mask;
            PINT->SIENR = mask;
            break;

        case TriggerMode::LowLevel:
            PINT->ISEL |= mask;
            PINT->CIENF = mask;
            PINT->SIENR = mask;
            break;

        default:
            return false;
    }

    clearFlag();
    return true;
}

void ExternalInterrupt::setCallback(Callback callback, void* context) {
    _callback = callback;
    _context = context;
}

void ExternalInterrupt::enable() {
    if (!isValid() || _channel >= kMaxChannels) {
        return;
    }

    clearFlag();
    const Firmware::IrqnType irqn = getIrqn();
    Firmware::nvicClearPendingIrq(irqn);
    Firmware::nvicEnableIrq(irqn);
}

void ExternalInterrupt::disable() {
    if (_channel >= kMaxChannels) {
        return;
    }

    Firmware::nvicDisableIrq(getIrqn());
    const uint32_t mask = (1UL << _channel);
    PINT->CIENR = mask;
    PINT->CIENF = mask;
}

bool ExternalInterrupt::isPending() const {
    if (_channel >= kMaxChannels) {
        return false;
    }
    return (PINT->IST & (1UL << _channel)) != 0U;
}

void ExternalInterrupt::clearFlag() {
    if (_channel >= kMaxChannels) {
        return;
    }
    const uint32_t mask = (1UL << _channel);
    PINT->RISE = mask;
    PINT->FALL = mask;
    PINT->IST  = mask;
}

void ExternalInterrupt::handleIrq(uint8_t channel) {
    if (channel >= kMaxChannels) {
        return;
    }

    ExternalInterrupt* instance = _instances[channel];
    if (instance == nullptr) {
        const uint32_t mask = (1UL << channel);
        PINT->RISE = mask;
        PINT->FALL = mask;
        PINT->IST  = mask;
        return;
    }

    instance->clearFlag();
    if (instance->_callback != nullptr) {
        instance->_callback(instance->_context);
    }
}

} // namespace Lpc845::Drivers

extern "C" {

void PIN_INT0_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(0U); }
void PIN_INT1_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(1U); }
void PIN_INT2_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(2U); }
void PIN_INT3_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(3U); }
void PIN_INT4_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(4U); }
void PIN_INT5_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(5U); }
void PIN_INT6_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(6U); }
void PIN_INT7_IRQHandler(void) { Lpc845::Drivers::ExternalInterrupt::handleIrq(7U); }

} // extern "C"
