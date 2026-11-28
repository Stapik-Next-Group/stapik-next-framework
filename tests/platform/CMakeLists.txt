if(WIN32)
    set(expected_platform windows)
else()
    set(expected_platform linux)
endif()

add_executable(stapik_platform_name_test platform_name_test.cpp)
target_link_libraries(stapik_platform_name_test PRIVATE stapik::platform stapik::options)
target_compile_definitions(stapik_platform_name_test PRIVATE EXPECTED_PLATFORM="${expected_platform}")

add_test(NAME platform_name COMMAND stapik_platform_name_test)