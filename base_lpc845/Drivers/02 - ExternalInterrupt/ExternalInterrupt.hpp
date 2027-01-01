/**
 * @file ExternalInterrupt.hpp
 * @brief Driver de interrupciones de pin (PINT) para LPC845 sobre `Core::Interfaces::IExternalInterrupt`.
 */

#ifndef DRIVERS_EXTERNAL_INTERRUPT_HPP_
#define DRIVERS_EXTERNAL_INTERRUPT_HPP_

#include <cstdint>
#include "IExternalInterrupt.hpp"
#include "LPC845Iocon.hpp"
#include "LPC845Pin.hpp"
#include "LPC845.h"
#include "CortexM0Nvic.hpp"


namespace Lpc845::Drivers {

/**
 * @brief Controlador de un canal `PINT` (0..7) del LPC845.
 *
 * Configura `SYSCON->PINTSEL`, los registros del bloque `PINT` (`ISEL`, `SIENR`,
 * `CIENR`, `SIENF`, `CIENF`, `RISE`, `FALL`, `IST`) y el NVIC mediante el fallback
 * de `Firmware::CortexM0Nvic.hpp`.
 */
class ExternalInterrupt final : public Firmware::LPC845Pin,
                                public Core::Interfaces::IExternalInterrupt {
public:
    using Port = Firmware::Port;

    static constexpr uint8_t kMaxChannels = 8U;

    /**
     * @brief Construye una interrupción externa asociada a un pin físico y un canal PINT.
     * @param port Puerto físico del LPC845.
     * @param pin Número de pin dentro del puerto.
     * @param channel Canal `PINT` asignado (`0` a `7`).
     * @param mode Modo de disparo inicial.
     */
    ExternalInterrupt(Port port,
                      uint8_t pin,
                      uint8_t channel,
                      TriggerMode mode = TriggerMode::RisingEdge);

    ~ExternalInterrupt() override;

    ExternalInterrupt(const ExternalInterrupt&) = delete;
    ExternalInterrupt& operator=(const ExternalInterrupt&) = delete;

    /** @brief Configura el modo de disparo (flanco o nivel) en el bloque `PINT`. */
    bool configure(TriggerMode mode) override;

    /** @brief Registra el callback y su contexto para el canal. */
    void setCallback(Callback callback, void* context = nullptr) override;

    /** @brief Habilita la interrupción en `PINT` y en el NVIC. */
    void enable() override;

    /** @brief Deshabilita la interrupción en `PINT` y en el NVIC. */
    void disable() override;

    /** @brief Indica si el bit correspondiente en `PINT->IST` está activo. */
    bool isPending() const override;

    /** @brief Limpia los flags `RISE`, `FALL` e `IST` del canal. */
    void clearFlag() override;

    /** @brief Devuelve el canal PINT asignado (`0..7`). */
    uint8_t getChannel() const { return _channel; }

    /**
     * @brief Despachador llamado desde los vectores `PIN_INT0_IRQHandler`..`PIN_INT7_IRQHandler`.
     * @param channel Canal PINT que disparó la interrupción (`0..7`).
     */
    static void handleIrq(uint8_t channel);

private:
    uint8_t _channel = kMaxChannels;
    TriggerMode _mode = TriggerMode::RisingEdge;
    Callback _callback = nullptr;
    void* _context = nullptr;

    static ExternalInterrupt* _instances[kMaxChannels];

    void initPintHardware();
    Firmware::IrqnType getIrqn() const;
};

} // namespace Lpc845::Drivers

#endif // DRIVERS_EXTERNAL_INTERRUPT_HPP_
