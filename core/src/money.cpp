#include <stapik/core/domain/money.hpp>

#include <utility>
#include <limits>
#include <stdexcept>

namespace stapik::domain
{
    Money::Money(const std::int64_t minorUnits, Currency currency) :
        m_minorUnits(minorUnits),
        m_currency(std::move(currency)) { }

    Money Money::operator+(const Money &other) const
    {
        if ((other.m_minorUnits > 0 && m_minorUnits > std::numeric_limits<std::int64_t>::max() - other.m_minorUnits) ||
            (other.m_minorUnits < 0 && m_minorUnits < std::numeric_limits<std::int64_t>::min() - other.m_minorUnits))
        {
            throw std::overflow_error("Money addition overflow");
        }

        return { m_minorUnits + other.m_minorUnits, m_currency };
    }

    Money Money::operator-(const Money &other) const
    {
        return *this + -other;
    }

    Money Money::operator-() const
    {
        if (m_minorUnits == std::numeric_limits<std::int64_t>::min())
            throw std::overflow_error("Money negation overflow");

        return { -m_minorUnits, m_currency };
    }

    Money & Money::operator+=(const Money &other)
    {
        *this = *this + other;
        return *this;
    }

    Money & Money::operator-=(const Money &other)
    {
        *this = *this - other;
        return *this;
    }

    std::int64_t Money::minorUnits() const
    {
        return m_minorUnits;
    }

    const Currency & Money::currency() const
    {
        return m_currency;
    }
}
