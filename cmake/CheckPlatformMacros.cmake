set(excluded_pattern "^(platform|tests/fixtures|build|cmake-build[^/]*|\\.git|\\.idea)/")
set(forbidden_pattern "(_WIN32|_WIN64|__MINGW32__|__linux__|__unix__|__APPLE__|__ANDROID__|G_OS_WIN32|G_OS_UNIX)")

file(GLOB_RECURSE sources
        "${SOURCE_DIR}/*.cpp"
        "${SOURCE_DIR}/*.hpp"
        "${SOURCE_DIR}/*.h"
        "${SOURCE_DIR}/*.in")

set(violations "")

foreach(source IN LISTS sources)
    file(RELATIVE_PATH relative "${SOURCE_DIR}" "${source}")
    if(relative MATCHES "${excluded_pattern}")
        continue()
    endif()
    file(STRINGS "${source}" matches REGEX "${forbidden_pattern}")
    if(matches)
        list(APPEND violations "${relative}")
    endif()
endforeach()

if(violations)
    list(JOIN violations "\n  " report)
    message(FATAL_ERROR "Operating-system macros found outside platform:\n  ${report}")
endif()