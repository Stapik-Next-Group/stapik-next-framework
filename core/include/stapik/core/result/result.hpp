#pragma once

#include <expected>

#include "stapik/core/error/error.hpp"

namespace stapik::core::result
{
    template <typename Value, typename ErrorType = error::Error>
    using Result = std::expected<Value, ErrorType>;
}
