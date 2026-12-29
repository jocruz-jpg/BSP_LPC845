/**
 * @file SysTickSource.cpp
 * @brief Implementación de Firmware::SysTickSource y SysTick_Handler.
 * @date 2026-DIC-29
 * @ingroup Firmware
 */

#include "SysTickSource.h"

namespace {

// Reemplazar por CMSIS (__get_PRIMASK / __set_PRIMASK / __disable_irq) si está disponible.
class CriticalSection {
public:
    CriticalSection() : primask_(readAndDisableIrq()) {}
    ~CriticalSection() { restoreIrq(primask_); }

    CriticalSection(const CriticalSection&) = delete;
    CriticalSection& operator=(const CriticalSection&) = delete;

private:
    uint32_t primask_;

    static uint32_t readAndDisableIrq() {
        uint32_t state = 0U;
#if defined(__GNUC__) && (defined(__arm__) || defined(__thumb__))
        __asm volatile("mrs %0, primask\n\tcpsid i" : "=r"(state) :: "memory");
#endif
        return state;
    }

    static void restoreIrq(uint32_t state) {
#if defined(__GNUC__) && (defined(__arm__) || defined(__thumb__))
        __asm volatile("msr primask, %0" :: "r"(state) : "memory");
#else
        (void)state;
#endif
    }
};

// Registros SysTick del núcleo Cortex-M0+ (0xE000E010..0xE000E018).
constexpr uintptr_t SYST_CSR_ADDR = 0xE000E010UL;
constexpr uintptr_t SYST_RVR_ADDR = 0xE000E014UL;
constexpr uintptr_t SYST_CVR_ADDR = 0xE000E018UL;

constexpr uint32_t SYST_CSR_ENABLE     = (1UL << 0);
constexpr uint32_t SYST_CSR_TICKINT    = (1UL << 1);
constexpr uint32_t SYST_CSR_CLKSOURCE  = (1UL << 2);

volatile uint32_t& regSystCsr() { return *reinterpret_cast<volatile uint32_t*>(SYST_CSR_ADDR); }
volatile uint32_t& regSystRvr() { return *reinterpret_cast<volatile uint32_t*>(SYST_RVR_ADDR); }
volatile uint32_t& regSystCvr() { return *reinterpret_cast<volatile uint32_t*>(SYST_CVR_ADDR); }

} // namespace

namespace Firmware {

SysTickSource& SysTickSource::instance() {
    static SysTickSource source;
    return source;
}

bool SysTickSource::init(uint32_t tickPeriodUs,
                           uint32_t cpuClockHz,
                           ClockSource clockSource) {
    if (tickPeriodUs == 0U || cpuClockHz == 0U) {
        return false;
    }

    const uint64_t tickClockHz = (clockSource == ClockSource::ProcessorClockDiv2)
                                     ? (static_cast<uint64_t>(cpuClockHz) / 2ULL)
                                     : static_cast<uint64_t>(cpuClockHz);

    // RELOAD = (tickClockHz * tickPeriodUs) / 1e6 - 1
    const uint64_t ticksPerPeriod = (tickClockHz * static_cast<uint64_t>(tickPeriodUs)) / 1000000ULL;
    if (ticksPerPeriod == 0ULL || (ticksPerPeriod - 1ULL) > MAX_RELOAD_VALUE) {
        return false;
    }

    const uint32_t reload = static_cast<uint32_t>(ticksPerPeriod - 1ULL);

    disable();

    {
        CriticalSection cs;
        tickPeriodUs_ = tickPeriodUs;
        pendingTicks_ = 0U;
        totalTicks_ = 0U;
        droppedBatchTicks_ = 0U;
        initialized_ = true;
    }

    regSystRvr() = reload;
    regSystCvr() = 0U; // Limpia contador y COUNTFLAG antes de habilitar.

    uint32_t csr = SYST_CSR_ENABLE | SYST_CSR_TICKINT;
    if (clockSource == ClockSource::ProcessorClock) {
        csr |= SYST_CSR_CLKSOURCE;
    }

    regSystCsr() = csr;

    {
        CriticalSection cs;
        active_ = true;
    }

    return true;
}

void SysTickSource::enable() {
    CriticalSection cs;
    if (!initialized_) {
        return;
    }
    regSystCsr() |= (SYST_CSR_ENABLE | SYST_CSR_TICKINT);
    active_ = true;
}

void SysTickSource::disable() {
    CriticalSection cs;
    regSystCsr() &= ~(SYST_CSR_ENABLE | SYST_CSR_TICKINT);
    active_ = false;
}

uint32_t SysTickSource::dispatchPendingTicks(uint32_t maxBatch) {
    uint32_t batch = 0U;

    {
        CriticalSection cs;
        batch = pendingTicks_;
        pendingTicks_ = 0U;

        if (maxBatch > 0U && batch > maxBatch) {
            const uint32_t excess = batch - maxBatch;
            pendingTicks_ += excess;
            droppedBatchTicks_ += excess;
            batch = maxBatch;
        }
    }

    for (uint32_t i = 0U; i < batch; ++i) {
        // Copia local defensiva del puntero por si un observador se desuscribe durante onTick().
        Core::Interfaces::ITickObserver* snapshot[MAX_OBSERVERS]{};
        std::size_t count = 0U;

        {
            CriticalSection cs;
            for (std::size_t j = 0U; j < MAX_OBSERVERS; ++j) {
                if (observers_[j] != nullptr) {
                    snapshot[count++] = observers_[j];
                }
            }
        }

        for (std::size_t j = 0U; j < count; ++j) {
            snapshot[j]->onTick();
        }
    }

    return batch;
}

uint32_t SysTickSource::getTotalTicks() const {
    CriticalSection cs;
    return totalTicks_;
}

uint32_t SysTickSource::getPendingTicks() const {
    CriticalSection cs;
    return pendingTicks_;
}

uint32_t SysTickSource::getDroppedBatchTicks() const {
    CriticalSection cs;
    return droppedBatchTicks_;
}

bool SysTickSource::subscribe(Core::Interfaces::ITickObserver* observer) {
    if (observer == nullptr) {
        return false;
    }

    CriticalSection cs;
    std::size_t freeSlot = MAX_OBSERVERS;

    for (std::size_t i = 0U; i < MAX_OBSERVERS; ++i) {
        if (observers_[i] == observer) {
            return false; // Ya registrado.
        }
        if (observers_[i] == nullptr && freeSlot == MAX_OBSERVERS) {
            freeSlot = i;
        }
    }

    if (freeSlot == MAX_OBSERVERS) {
        return false; // Sin espacio en tabla estática.
    }

    observers_[freeSlot] = observer;
    return true;
}

bool unsubscribeObserverSlot(Core::Interfaces::ITickObserver* (&observers)[SysTickSource::MAX_OBSERVERS],
                             Core::Interfaces::ITickObserver* observer) {
    for (std::size_t i = 0U; i < SysTickSource::MAX_OBSERVERS; ++i) {
        if (observers[i] == observer) {
            observers[i] = nullptr;
            return true;
        }
    }
    return false;
}

bool SysTickSource::unsubscribe(Core::Interfaces::ITickObserver* observer) {
    if (observer == nullptr) {
        return false;
    }

    CriticalSection cs;
    return unsubscribeObserverSlot(observers_, observer);
}

uint32_t SysTickSource::getTickPeriodUs() const {
    CriticalSection cs;
    return tickPeriodUs_;
}

bool SysTickSource::isTickActive() const {
    CriticalSection cs;
    return active_;
}

void SysTickSource::handleInterrupt() {
    // ISR mínima: sin bloqueos, sin loops de observadores ni memoria dinámica.
    ++totalTicks_;
    ++pendingTicks_;
}

} // namespace Firmware

extern "C" void SysTick_Handler(void) {
    Firmware::SysTickSource::instance().handleInterrupt();
}
