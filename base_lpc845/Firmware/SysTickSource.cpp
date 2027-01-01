/**
 * @file SysTickSource.cpp
 */

#include "SysTickSource.hpp"

namespace {

// Sección crítica mínima para sincronizar ISR y lazo principal sin CMSIS obligatorio.
class CriticalSection {
public:
    CriticalSection() : _primask(readAndDisableIrq()) {}
    ~CriticalSection() { restoreIrq(_primask); }

    CriticalSection(const CriticalSection&) = delete;
    CriticalSection& operator=(const CriticalSection&) = delete;

private:
    uint32_t _primask = 0U;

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

constexpr uintptr_t kSystCsrAddr = 0xE000E010UL;
constexpr uintptr_t kSystRvrAddr = 0xE000E014UL;
constexpr uintptr_t kSystCvrAddr = 0xE000E018UL;

constexpr uint32_t kSystCsrEnable    = (1UL << 0);
constexpr uint32_t kSystCsrTickInt   = (1UL << 1);
constexpr uint32_t kSystCsrClkSource = (1UL << 2);

volatile uint32_t& regSystCsr() { return *reinterpret_cast<volatile uint32_t*>(kSystCsrAddr); }
volatile uint32_t& regSystRvr() { return *reinterpret_cast<volatile uint32_t*>(kSystRvrAddr); }
volatile uint32_t& regSystCvr() { return *reinterpret_cast<volatile uint32_t*>(kSystCvrAddr); }

} // namespace

namespace Lpc845::Firmware {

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

    const uint64_t ticksPerPeriod = (tickClockHz * static_cast<uint64_t>(tickPeriodUs)) / 1000000ULL;
    if (ticksPerPeriod == 0ULL || (ticksPerPeriod - 1ULL) > kMaxReloadValue) {
        return false;
    }

    const uint32_t reload = static_cast<uint32_t>(ticksPerPeriod - 1ULL);

    disable();

    {
        CriticalSection cs;
        _tickPeriodUs = tickPeriodUs;
        _pendingTicks = 0U;
        _totalTicks = 0U;
        _droppedBatchTicks = 0U;
        _initialized = true;
    }

    regSystRvr() = reload;
    // Escribir CVR limpia el contador y COUNTFLAG antes de habilitar.
    regSystCvr() = 0U;

    uint32_t csr = kSystCsrEnable | kSystCsrTickInt;
    if (clockSource == ClockSource::ProcessorClock) {
        csr |= kSystCsrClkSource;
    }
    regSystCsr() = csr;

    {
        CriticalSection cs;
        _active = true;
    }

    return true;
}

void SysTickSource::enable() {
    CriticalSection cs;
    if (!_initialized) {
        return;
    }
    regSystCsr() |= (kSystCsrEnable | kSystCsrTickInt);
    _active = true;
}

void SysTickSource::disable() {
    CriticalSection cs;
    regSystCsr() &= ~(kSystCsrEnable | kSystCsrTickInt);
    _active = false;
}

uint32_t SysTickSource::dispatchPendingTicks(uint32_t maxBatch) {
    uint32_t batch = 0U;

    {
        CriticalSection cs;
        const uint32_t available = _pendingTicks;
        if (maxBatch > 0U && available > maxBatch) {
            batch = maxBatch;
            _pendingTicks = available - maxBatch;
            _droppedBatchTicks += (available - maxBatch);
        } else {
            batch = available;
            _pendingTicks = 0U;
        }
    }

    for (uint32_t i = 0U; i < batch; ++i) {
        Core::Interfaces::ITickObserver* snapshot[kMaxObservers]{};
        std::size_t count = 0U;

        {
            CriticalSection cs;
            for (std::size_t j = 0U; j < kMaxObservers; ++j) {
                if (_observers[j] != nullptr) {
                    snapshot[count++] = _observers[j];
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
    return _totalTicks;
}

uint32_t SysTickSource::getPendingTicks() const {
    CriticalSection cs;
    return _pendingTicks;
}

uint32_t SysTickSource::getDroppedBatchTicks() const {
    CriticalSection cs;
    return _droppedBatchTicks;
}

bool SysTickSource::subscribe(Core::Interfaces::ITickObserver* observer) {
    if (observer == nullptr) {
        return false;
    }

    CriticalSection cs;
    std::size_t freeSlot = kMaxObservers;

    for (std::size_t i = 0U; i < kMaxObservers; ++i) {
        if (_observers[i] == observer) {
            return false;
        }
        if (_observers[i] == nullptr && freeSlot == kMaxObservers) {
            freeSlot = i;
        }
    }

    if (freeSlot == kMaxObservers) {
        return false;
    }

    _observers[freeSlot] = observer;
    return true;
}

bool SysTickSource::unsubscribe(Core::Interfaces::ITickObserver* observer) {
    if (observer == nullptr) {
        return false;
    }

    CriticalSection cs;
    for (std::size_t i = 0U; i < kMaxObservers; ++i) {
        if (_observers[i] == observer) {
            _observers[i] = nullptr;
            return true;
        }
    }
    return false;
}

uint32_t SysTickSource::getTickPeriodUs() const {
    CriticalSection cs;
    return _tickPeriodUs;
}

bool SysTickSource::isTickActive() const {
    CriticalSection cs;
    return _active;
}

void SysTickSource::handleInterrupt() {
    ++_totalTicks;
    ++_pendingTicks;
}

} // namespace Lpc845::Firmware

extern "C" void SysTick_Handler(void) {
    Lpc845::Firmware::SysTickSource::instance().handleInterrupt();
}
