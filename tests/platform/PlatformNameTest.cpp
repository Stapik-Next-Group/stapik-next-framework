#include <stapik/platform/PlatformName.hpp>

int main()
{
    return stapik::platform::platformName() == EXPECTED_PLATFORM ? 0 : 1;
}