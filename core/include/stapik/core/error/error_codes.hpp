#pragma once

#include <string_view>
#include <utility>

namespace stapik::core::error
{
    enum class ErrorCode
    {
        Unknown
    };

    constexpr std::string_view to_string(const ErrorCode code) noexcept
    {
        switch (code)
        {
            case ErrorCode::Unknown:
                return "Unknown";
        }
        std::unreachable();
    }
}