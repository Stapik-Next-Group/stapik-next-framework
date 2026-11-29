#pragma once

#include <string>

namespace stapik::domain
{
    struct Currency
    {
        std::string m_code;
        std::string m_symbol;
        bool m_symbolBeforeValue = false;

        bool operator==(const Currency&) const = default;
    };
}