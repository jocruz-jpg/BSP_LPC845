/**
 * @file Gpio.hpp
 * @brief Driver de GPIO para LPC845 sobre `LPC845Pin` y `Core::Interfaces::IGpio`.
 */

#ifndef DRIVERS_GPIO_HPP_
#define DRIVERS_GPIO_HPP_

#include <cstdint>
#include "IGpio.hpp"
#include "Firmware/LPC845Iocon.hpp"
#include "Drivers/00 - Pin/LPC845Pin.hpp"
#include "Pin.hpp"

namespace Lpc845::Drivers {

/**
 * @brief Controlador de pin GPIO para el LPC845.
 */
class Gpio final : public Firmware::LPC845Pin, public Core::Interfaces::IGpio {
public:
    using Port         = Firmware::Port;
    using PullMode     = Firmware::PullMode;
    using FilterMode   = Firmware::FilterMode;
    using ClkDiv       = Firmware::ClkDiv;
    using I2cMode      = Firmware::I2cMode;
    using IOConfig     = Firmware::IOConfig;
    using PinDirection = Core::Interfaces::pinDirection;

    /**
     * @brief Construye un GPIO con configuración IOCON por defecto.
     * @param port Puerto físico.
     * @param pin Número de pin dentro del puerto.
     * @param dir Dirección inicial del pin.
     * @param pull Modo eléctrico inicial.
     * @param activeLow `true` si la lógica activa es nivel bajo.
     */
    Gpio(Port port,
         uint8_t pin,
         PinDirection dir,
         PullMode pull = PullMode::PullUp,
         bool activeLow = false);

    /**
     * @brief Construye un GPIO con configuración IOCON explícita.
     * @param port Puerto físico.
     * @param pin Número de pin dentro del puerto.
     * @param dir Dirección inicial del pin.
     * @param ioCfg Configuración eléctrica y de filtro.
     * @param activeLow `true` si la lógica activa es nivel bajo.
     */
    Gpio(Port port,
         uint8_t pin,
         PinDirection dir,
         const IOConfig& ioCfg,
         bool activeLow = false);

    /** @brief Cambia la dirección del pin en hardware. */
    void setDirection(PinDirection dir) override;

    /** @brief Escribe el estado lógico del pin (respetando `activeLow`). */
    void write(bool value) override;

    /** @brief Lee el estado lógico del pin (respetando `activeLow`). */
    bool read() const override;

    /** @brief Invierte el estado físico del pin en hardware. */
    void toggle() override;

private:
    bool _activeLow;
    PinDirection _direction;

    void initGpio(PinDirection dir, const IOConfig& ioCfg);
};

} // namespace Lpc845::Drivers

#endif // DRIVERS_GPIO_HPP_
