include(FetchContent)
FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)

add_subdirectory(core)
add_subdirectory(smoke)
add_subdirectory(platform)

add_test(NAME platform_macros_absent
        COMMAND ${CMAKE_COMMAND}
            -DSOURCE_DIR=${PROJECT_SOURCE_DIR}
            -P ${PROJECT_SOURCE_DIR}/cmake/CheckPlatformMacros.cmake)

add_test(NAME platform_macros_detected
        COMMAND ${CMAKE_COMMAND}
        -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/fixtures/forbidden_macro
        -P ${PROJECT_SOURCE_DIR}/cmake/CheckPlatformMacros.cmake)

set_tests_properties(platform_macros_detected PROPERTIES
        PASS_REGULAR_EXPRESSION "Operating-system macros found outside platform")

add_test(NAME layering_upward_dependency_rejected
        COMMAND ${CMAKE_COMMAND}
        -S ${CMAKE_CURRENT_SOURCE_DIR}/fixtures/upward_dependency
        -B ${CMAKE_CURRENT_BINARY_DIR}/upward_dependency
        -DSTAPIK_CMAKE_DIR=${PROJECT_SOURCE_DIR}/cmake)

set_tests_properties(layering_upward_dependency_rejected PROPERTIES
        PASS_REGULAR_EXPRESSION "must not depend on")

foreach(mode subdirectory fetch)
    add_test(NAME consumer_${mode}_configure
            COMMAND ${CMAKE_COMMAND}
            -S ${CMAKE_CURRENT_SOURCE_DIR}/consumer
            -B ${CMAKE_CURRENT_BINARY_DIR}/consumer_${mode}
            -DSTAPIK_CONSUMER_MODE=${mode}
            -DSTAPIK_FRAMEWORK_DIR=${PROJECT_SOURCE_DIR}
            -DSTAPIK_BUILD_UI=OFF)

    add_test(NAME consumer_${mode}_build
            COMMAND ${CMAKE_COMMAND}
            --build ${CMAKE_CURRENT_BINARY_DIR}/consumer_${mode})
    set_tests_properties(consumer_${mode}_build PROPERTIES
            DEPENDS consumer_${mode}_configure)
endforeach()