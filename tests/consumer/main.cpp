#include <stapik/core/module_name.hpp>

int main()
{
    return stapik::core::moduleName == "core" ? 0 : 1;
}