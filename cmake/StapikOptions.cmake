if (MSVC)
    set(stapik_warning_flags /W4 /permissive-)
    set(stapik_error_flag /WX)
else ()
    set(stapik_warning_flags -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    set(stapik_error_flag -Werror)
endif ()

add_library(stapik_options INTERFACE)
add_library(stapik::options ALIAS stapik_options)

target_compile_features(stapik_options INTERFACE cxx_std_23)
target_compile_options(stapik_options INTERFACE ${stapik_warning_flags})

if(STAPIK_WARNINGS_AS_ERRORS)
    target_compile_options(stapik_options INTERFACE ${stapik_error_flag})
endif()