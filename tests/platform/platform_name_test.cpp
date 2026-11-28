#include <stapik/platform/platform_name.hpp>

int main()
{
    return stapik::platform::platformName() == EXPECTED_PLATFORM ? 0 : 1;
}