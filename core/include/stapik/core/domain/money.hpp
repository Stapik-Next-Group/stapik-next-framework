#pragma once

#include "currency.hpp"

#include <cstdint>

namespace stapik::domain
{
    class Money
    {
    public:
        Money() = default;
        Money(std::int64_t minorUnits, Currency currency);

        [[nodiscard]] Money operator+(const Money& other) const;
        [[nodiscard]] Money operator-(const Money& other) const;
        [[nodiscard]] Money operator-() const;

        Money& operator+=(const Money& other);
        Money& operator-=(const Money& other);

        [[nodiscard]] std::int64_t minorUnits() const;
        [[nodiscard]] const Currency& currency() const;
    private:
        std::int64_t m_minorUnits = 0;
        Currency m_currency;
    };
}
