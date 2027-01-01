/**
 * @file ITickSource.hpp
 * @brief Contrato para fuentes de pulsos periódicos (publicador de ticks).
 * @date 2026-DIC-29
 * @ingroup CoreInterfaces
 */

#ifndef CORE_INTERFACES_ITICK_SOURCE_HPP
#define CORE_INTERFACES_ITICK_SOURCE_HPP

#include <cstdint>

namespace Core::Interfaces {

class ITickObserver;

/**
 * @brief Interfaz de fuente de tiempo capaz de registrar y notificar observadores.
 *
 * Permite inyectar distintas implementaciones (SysTick del Cortex-M0+, timers
 * hardware del LPC845 o fuentes simuladas en pruebas) sin acoplar el núcleo.
 */
class ITickSource {
public:
    /** @brief Destructor virtual por defecto. */
    virtual ~ITickSource() = default;

    /**
     * @brief Registra un observador para recibir llamadas a onTick().
     *
     * @param observer Puntero no nulo al observador a suscribir.
     * @return true si se registró correctamente; false si es nulo, ya estaba
     *         registrado o se alcanzó la capacidad estática máxima.
     */
    virtual bool subscribe(ITickObserver* observer) = 0;

    /**
     * @brief Elimina un observador previamente registrado.
     *
     * @param observer Puntero al observador a desuscribir.
     * @return true si se encontraba registrado y fue removido; false en caso contrario.
     */
    virtual bool unsubscribe(ITickObserver* observer) = 0;

    /**
     * @brief Devuelve el período nominal de cada tick en microsegundos.
     *
     * @return Resolución temporal configurada (por ejemplo, 1000 para 1 ms).
     */
    virtual uint32_t getTickPeriodUs() const = 0;

    /**
     * @brief Indica si la fuente de ticks se encuentra activa.
     *
     * @return true si está emitiendo ticks; false en caso contrario.
     */
    virtual bool isTickActive() const = 0;
};

} // namespace hal

#endif // CORE_INTERFACES_ITICK_SOURCE_HPP

/*
 * Ejemplo conceptual de cableado (sin acoplar Core.Interfaces al LPC845):
 *
 *   class DriverTemporizadoAdapter : public Core::Interfaces::ITickObserver {
 *   public:
 *       explicit DriverTemporizadoAdapter(Core::Interfaces::ITickSource& source)
 *           : source_(source) {}
 *
 *       void init() {
 *           source_.subscribe(this);
 *       }
 *
 *       void onTick() override {
 *           // Reacción mínima: actualizar contador, avanzar SoftTimer o marcar flag.
 *           pendingTick_ = true;
 *       }
 *
 *   private:
 *       Core::Interfaces::ITickSource& source_;
 *       volatile bool pendingTick_ = false;
 *   };
 *
 *   // En el arranque del sistema (wiring):
 *   // SysTickSource& tickSource = SysTickSource::instance(); // Implementa ITickSource
 *   // DriverTemporizadoAdapter adapter(tickSource);
 *   // adapter.init();
 */

