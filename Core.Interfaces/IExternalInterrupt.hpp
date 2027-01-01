/**
 * @file IExternalInterrupt.h
 * @brief Contrato abstracto para interrupciones externas asociadas a un pin físico.
 */

#ifndef CORE_INTERFACES_IEXTERNAL_INTERRUPT_H_
#define CORE_INTERFACES_IEXTERNAL_INTERRUPT_H_

#include <cstdint>

namespace Core::Interfaces {

/**
 * @brief Interfaz para configurar y atender una interrupción externa de pin.
 */
class IExternalInterrupt {
public:
    /** @brief Modo de disparo de la interrupción externa. */
    enum class TriggerMode : uint8_t {
        RisingEdge  = 0U,
        FallingEdge = 1U,
        BothEdges   = 2U,
        HighLevel   = 3U,
        LowLevel    = 4U
    };

    /** @brief Firma del callback ejecutado ante un evento de interrupción. */
    using Callback = void (*)(void* context);

    virtual ~IExternalInterrupt() = default;

    /**
     * @brief Configura el modo de disparo (flanco o nivel).
     * @param mode Modo de disparo deseado.
     * @return `true` si la configuración fue aplicada correctamente.
     */
    virtual bool configure(TriggerMode mode) = 0;

    /**
     * @brief Registra el callback y su contexto de usuario.
     * @param callback Función invocada desde la ISR (mantenerla corta).
     * @param context Puntero opaco pasado al callback.
     */
    virtual void setCallback(Callback callback, void* context = nullptr) = 0;

    /** @brief Habilita la interrupción en el periférico y en el controlador (NVIC). */
    virtual void enable() = 0;

    /** @brief Deshabilita la interrupción en el periférico y en el controlador (NVIC). */
    virtual void disable() = 0;

    /** @brief Indica si existe una solicitud de interrupción pendiente para este canal. */
    virtual bool isPending() const = 0;

    /** @brief Limpia las banderas de flanco/estado pendientes en hardware. */
    virtual void clearFlag() = 0;
};

} // namespace Core::Interfaces

#endif // CORE_INTERFACES_IEXTERNAL_INTERRUPT_H_
