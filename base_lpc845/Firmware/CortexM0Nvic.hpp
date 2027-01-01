/**
 * @file CortexM0Nvic.hpp
 * @brief Helpers mínimos de NVIC para Cortex-M0+ cuando no se enlaza CMSIS.
 */

#ifndef FIRMWARE_CORTEX_M0_NVIC_HPP_
#define FIRMWARE_CORTEX_M0_NVIC_HPP_

#include <cstdint>

namespace Lpc845::Firmware {

using IrqnType = int32_t;

constexpr IrqnType kPinInt0Irqn = 24;

inline void nvicClearPendingIrq(IrqnType irqn) {
    if (irqn < 0) {
        return;
    }
    volatile auto* icpr = reinterpret_cast<volatile uint32_t*>(0xE000E280UL);
    *icpr = (1UL << (static_cast<uint32_t>(irqn) & 31U));
}

inline void nvicEnableIrq(IrqnType irqn) {
    if (irqn < 0) {
        return;
    }
    volatile auto* iser = reinterpret_cast<volatile uint32_t*>(0xE000E100UL);
    *iser = (1UL << (static_cast<uint32_t>(irqn) & 31U));
}

inline void nvicDisableIrq(IrqnType irqn) {
    if (irqn < 0) {
        return;
    }
    volatile auto* icer = reinterpret_cast<volatile uint32_t*>(0xE000E180UL);
    *icer = (1UL << (static_cast<uint32_t>(irqn) & 31U));
}

} // namespace Lpc845::Firmware

#endif // FIRMWARE_CORTEX_M0_NVIC_HPP_
