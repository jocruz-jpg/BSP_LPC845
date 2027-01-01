/**
 * @file ITickObserver.hpp
 * @brief Contrato para componentes o adaptadores que reaccionan a un pulso de tiempo fijo.
 * @date 2026-DIC-29
 * @ingroup CoreInterfaces
 */

#ifndef CORE_INTERFACES_ITICK_OBSERVER_HPP
#define CORE_INTERFACES_ITICK_OBSERVER_HPP

namespace Core::Interfaces {

/**
 * @brief Interfaz observador para recibir notificaciones periódicas de tick.
 *
 * Diseñada para desacoplar fuentes de tiempo (por ejemplo, SysTick o CTIMER)
 * de los controladores o adaptadores que necesitan temporización.
 *
 * @note Mantener la ejecución dentro de onTick() corta y determinista; evitar
 *       bloqueos, I/O lento o asignaciones dinámicas.
 */
class ITickObserver {
public:
    /** @brief Destructor virtual por defecto. */
    virtual ~ITickObserver() = default;

    /**
     * @brief Notifica el avance de un tick de resolución fija.
     */
    virtual void onTick() = 0;
};

} // namespace hal

#endif // CORE_INTERFACES_ITICK_OBSERVER_HPP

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
