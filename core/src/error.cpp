#include "stapik/core/error/error.hpp"

stapik::core::error::Error::Error() : runtime_error("Unknown error"),
                                      m_code("Unknown"),
                                      m_message("Unknown error") {}

stapik::core::error::Error::Error(const std::string_view &code, const std::string_view &message) :
    runtime_error(message.data()),
    m_code(code),
    m_message(message) {}

std::string_view stapik::core::error::Error::getCode() const
{
    return m_code;
}

std::string_view stapik::core::error::Error::getMessage() const
{
    return m_message;
}
