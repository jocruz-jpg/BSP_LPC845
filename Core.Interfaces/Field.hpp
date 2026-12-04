#pragma once
#include <cstdint>

template<
    typename Reg,
    uint8_t Position,
    uint8_t Width = 1,
    typename Value = typename Reg::value_type>
class Field
{
    static_assert(Width > 0);
    static_assert(Width <= sizeof(Value) * 8);

public:

    using value_type = Value;

    static constexpr value_type Mask =
        ((static_cast<value_type>(1u) << Width) - 1u)
        << Position;

    static inline value_type read()
    {
        return (Reg::read() & Mask) >> Position;
    }

    static inline void write(value_type value)
    {
        auto reg = Reg::read();

        reg &= ~Mask;

        reg |= (value << Position) & Mask;

        Reg::write(reg);
    }
};

