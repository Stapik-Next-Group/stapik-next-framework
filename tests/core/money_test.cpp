#include "stapik/core/domain/money.hpp"
#include "stapik/core/domain/currency.hpp"

#include <gtest/gtest.h>

namespace 
{
    using stapik::domain::Currency;
    using stapik::domain::Money;

    Currency pln()
    {
        return Currency{ .m_code = "PLN", .m_symbol = "zł", .m_symbolBeforeValue = false };
    }
}

TEST(MoneyTest, StoresMinorUnitsAndCurrency)
{
    const Money money(12345, pln());

    EXPECT_EQ(money.minorUnits(), 12345);
    EXPECT_EQ(money.currency().m_code, "PLN");
}

TEST(MoneyTest, AddsAndSubtractsWithinOneCurrency)
{
    const Money sum = Money(1000, pln()) + Money(250, pln());
    const Money difference = Money(1000, pln()) - Money(1500, pln());

    EXPECT_EQ(sum.minorUnits(), 1250);
    EXPECT_EQ(difference.minorUnits(), -500);
    EXPECT_EQ((-Money(300, pln())).minorUnits(), -300);
}

TEST(MoneyTest, CompoundAssignmentUpdatesTheValue)
{
    Money money(100, pln());

    money += Money(50, pln());
    money -= Money(30, pln());

    EXPECT_EQ(money.minorUnits(), 120);
}

TEST(MoneyTest, OverflowIsReportedInsteadOfWrapping)
{
    constexpr auto maxValue = std::numeric_limits<std::int64_t>::max();
    constexpr auto minValue = std::numeric_limits<std::int64_t>::min();

    EXPECT_THROW(static_cast<void>(Money(maxValue, pln()) + Money(1, pln())), std::overflow_error);
    EXPECT_THROW(static_cast<void>(Money(minValue, pln()) + Money(-1, pln())), std::overflow_error);
    EXPECT_THROW(static_cast<void>(-Money(minValue, pln())), std::overflow_error);
    EXPECT_EQ((Money(maxValue - 1, pln()) + Money(1, pln())).minorUnits(), maxValue);
}