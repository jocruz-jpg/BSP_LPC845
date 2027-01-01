/**
 * @file LPC845Iocon.cpp
 * @date 2027-ENE-01
 * @author Joe N. Cruz (jocruz@frba.utn.edu.ar)
 */

#include "LPC845Iocon.hpp"

namespace Lpc845::Firmware {

namespace {

constexpr uint8_t kInvalidIoconIndex = 0xFFU;

constexpr uint8_t kIoconIndexPio0[] = {
    17U, 11U, 6U, 5U, 4U, 3U, 16U, 15U, 4U, 13U, 8U, 7U, 2U, 1U, 18U, 10U,
    9U, 0U, 30U, 29U, 28U, 27U, 26U, 25U, 24U, 23U, 22U, 21U, 20U, 0U, 0U, 35U
};

constexpr uint8_t kIoconIndexPio1[] = {
    36U, 37U, 3U, 41U, 42U, 43U, 46U, 49U, 31U, 32U, 55U, 54U, 33U, 34U, 39U, 40U,
    44U, 45U, 47U, 48U, 52U, 53U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 50U, 51U
};

} // namespace

uint8_t getIoconIndex(Port port, uint8_t pin) {
    if (port == Port::Port0) {
        if (pin >= (sizeof(kIoconIndexPio0) / sizeof(kIoconIndexPio0[0]))) {
            return kInvalidIoconIndex;
        }
        return kIoconIndexPio0[pin];
    }

    if (port == Port::Port1) {
        if (pin >= (sizeof(kIoconIndexPio1) / sizeof(kIoconIndexPio1[0]))) {
            return kInvalidIoconIndex;
        }
        return kIoconIndexPio1[pin];
    }

    return kInvalidIoconIndex;
}

bool isPinMapped(Port port, uint8_t pin) {
    if (port == Port::Port0) {
        return pin < (sizeof(kIoconIndexPio0) / sizeof(kIoconIndexPio0[0]));
    }
    if (port == Port::Port1) {
        // Encapsulado LQFP48: PIO1_0..PIO1_9 (ajustar si se compila para LQFP64).
        return pin < 10U;
    }
    return false;
}

void applyIoconConfig(Port port,
                      uint8_t pin,
                      const IOConfig& ioCfg,
                      bool configureInputFields) {
    const uint8_t idx = getIoconIndex(port, pin);
    if (idx == kInvalidIoconIndex || !isPinMapped(port, pin)) {
        return;
    }

    // Excepciones de hardware del LPC845: PIO0_10/11 (I2C) y PIO0_17 (DAC).
    if (port == Port::Port0 && (pin == 10U || pin == 11U)) {
        IOCON->PIO[idx] &= ~IOCON_I2CMODE_MASK;
        IOCON->PIO[idx] |= IOCON_I2CMODE(ioCfg.bits.i2cMode);
    } else if (port == Port::Port0 && pin == 17U) {
        IOCON->PIO[idx] &= ~IOCON_DACMODE_MASK;
        IOCON->PIO[idx] |= IOCON_DACMODE(ioCfg.bits.dacMode);
    } else {
        IOCON->PIO[idx] &= ~IOCON_MODE_MASK;
        IOCON->PIO[idx] |= IOCON_MODE(ioCfg.bits.mode);

        IOCON->PIO[idx] &= ~IOCON_HYS_MASK;
        IOCON->PIO[idx] |= IOCON_HYS(ioCfg.bits.hysteresis);

        IOCON->PIO[idx] &= ~IOCON_OD_MASK;
        IOCON->PIO[idx] |= IOCON_OD(ioCfg.bits.openDrain);
    }

    if (configureInputFields) {
        IOCON->PIO[idx] &= ~IOCON_INV_MASK;
        IOCON->PIO[idx] |= IOCON_INV(ioCfg.bits.invert);

        IOCON->PIO[idx] &= ~IOCON_SMODE_MASK;
        IOCON->PIO[idx] |= IOCON_SMODE(ioCfg.bits.filterMode);

        IOCON->PIO[idx] &= ~IOCON_CLKDIV_MASK;
        IOCON->PIO[idx] |= IOCON_CLKDIV(ioCfg.bits.filterClkDiv);
    }
}

} // namespace Lpc845::Firmware
