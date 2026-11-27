#pragma once

#include <string_view>

namespace stapik::platform
{
    [[nodiscard]] std::string_view platformName();
}