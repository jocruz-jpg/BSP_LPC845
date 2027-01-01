/**
 * @file ISoftTimer.hpp
 * @brief Contrato para temporizadores de software (one-shot o periódicos).
 * @ingroup CoreInterfaces
 */

#ifndef CORE_INTERFACES_ISOFT_TIMER_HPP
#define CORE_INTERFACES_ISOFT_TIMER_HPP

#include <types.h>
#include <cstdint>
namespace Core::Interfaces {

/**
 * @brief Interfaz de control para un temporizador de software.
 *
 * Abstrae el ciclo de vida y la consulta de estado de un timer sin acoplarlo
 * a un periférico concreto ni a la suscripción directa a ITickSource.
 */
class ISoftTimer {
public:
    /** @brief Modo de operación del temporizador. */
    enum class Mode : uint8_t {
        OneShot,  /**< Dispara una sola vez al expirar y se detiene. */
        Periodic  /**< Dispara y se recarga automáticamente en cada período. */
    };

    /**
     * @brief Firma de callback sin asignación dinámica (con contexto opcional).
     *
     * @param context Puntero opaco proporcionado al registrar el callback.
     */
    using Callback = void (*)(void* context);

    /** @brief Destructor virtual por defecto. */
    virtual ~ISoftTimer() = default;

    /**
     * @brief Configura el período en ticks y el modo del temporizador.
     *
     * @param periodTicks Cantidad de ticks hasta la expiración (> 0).
     * @param mode Modo OneShot o Periodic.
     * @return true si la configuración es válida; false en caso contrario.
     */
    virtual bool configure(uint32_t periodTicks, Mode mode) = 0;

    /**
     * @brief Registra o reemplaza el callback invocado al expirar.
     *
     * @param callback Puntero a función (puede ser nullptr para desactivar).
     * @param context Contexto pasado al callback.
     */
    virtual void setCallback(Callback callback, void* context = nullptr) = 0;

    /** @brief Inicia o reanuda la cuenta desde el estado actual. */
    virtual void start() = 0;

    /** @brief Detiene la cuenta conservando el estado de expiración. */
    virtual void stop() = 0;

    /** @brief Reinicia el contador al período configurado y arranca. */
    virtual void reset() = 0;

    /**
     * @brief Indica si el temporizador está contando activamente.
     *
     * @return true si está en marcha; false en caso contrario.
     */
    virtual bool isRunning() const = 0;

    /**
     * @brief Indica si el temporizador expiró desde el último start/reset/clear.
     *
     * @return true si expiró; false en caso contrario.
     */
    virtual bool isExpired() const = 0;

    /** @brief Limpia el indicador de expiración sin alterar la marcha. */
    virtual void clearExpired() = 0;

    /** @brief Devuelve el período configurado en ticks. */
    virtual uint32_t getPeriodTicks() const = 0;

    /** @brief Devuelve los ticks restantes estimados hasta la expiración. */
    virtual uint32_t getRemainingTicks() const = 0;
};

} // namespace hal

#endif // CORE_INTERFACES_ISOFT_TIMER_HPP
