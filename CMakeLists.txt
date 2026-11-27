cmake_minimum_required(VERSION 4.3)
project(stapik-next-framework VERSION 0.1.0 LANGUAGES CXX)

option(STAPIK_BUILD_TESTS "Build the framework tests" ${PROJECT_IS_TOP_LEVEL})
option(STAPIK_BUILD_UI "Build the GTK user interface module" ON)
option(STAPIK_WARNINGS_AS_ERRORS "Treat warnings as errors" ${PROJECT_IS_TOP_LEVEL})

include(${CMAKE_CURRENT_LIST_DIR}/cmake/StapikOptions.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/StapikModule.cmake)

add_subdirectory(core)
add_subdirectory(platform)
add_subdirectory(data)
add_subdirectory(net)
add_subdirectory(cloud)
add_subdirectory(testing)

if (STAPIK_BUILD_UI)
    add_subdirectory(ui)
endif ()

if (STAPIK_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif ()
