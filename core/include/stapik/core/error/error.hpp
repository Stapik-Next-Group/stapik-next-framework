#pragma once

#include <stdexcept>
#include <string_view>

namespace stapik::core::error
{
    class Error : public std::runtime_error
    {
    public:
        explicit Error();
        explicit Error(const std::string_view& code, const std::string_view& message);

        [[nodiscard]] std::string_view getCode() const;
        [[nodiscard]] std::string_view getMessage() const;
    private:
        std::string_view m_code;
        std::string_view m_message;
    };
}
