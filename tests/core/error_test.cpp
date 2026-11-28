#include <gtest/gtest.h>

#include "stapik/core/error/error.hpp"
#include "stapik/core/error/error_codes.hpp"

namespace stapik::core
{
    TEST(ErrorTest, DefaultCodeIsUnknown)
    {
        const error::Error error;
        EXPECT_EQ(error.getCode(), to_string(error::ErrorCode::Unknown));
    }

    TEST(ErrorTest, DefaultMessageIsNotEmpty)
    {
        const error::Error error;
        EXPECT_FALSE(error.getMessage().empty());
    }
}