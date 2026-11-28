#include <expected>
#include <gtest/gtest.h>

#include "stapik/core/error/error.hpp"
#include "stapik/core/result/result.hpp"

namespace stapik::core
{
    TEST(ResultTest, DefaultErrorTypeIsError)
    {
        constexpr bool sameType = std::is_same_v<result::Result<int>, std::expected<int, error::Error>>;
        EXPECT_TRUE(sameType);
    }

    TEST(ResultTest, CustomErrorTypeIsPassedThrough)
    {
        struct OtherError
        {
        };

        constexpr bool sameType = std::is_same_v<result::Result<int, OtherError>, std::expected<int, OtherError>>;
        EXPECT_TRUE(sameType);
    }
}