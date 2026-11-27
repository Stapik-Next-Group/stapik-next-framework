cmake_minimum_required(VERSION 4.3)
project(stapik-consumer LANGUAGES CXX)

set(STAPIK_CONSUMER_MODE "subdirectory" CACHE STRING "subdirectory or fetch")
set(STAPIK_FRAMEWORK_DIR "" CACHE PATH "Path to the framework sources")

if(STAPIK_CONSUMER_MODE STREQUAL "fetch")
    include(FetchContent)
    FetchContent_Declare(stapik-next SOURCE_DIR "${STAPIK_FRAMEWORK_DIR}")
    FetchContent_MakeAvailable(stapik-next)
else()
    add_subdirectory("${STAPIK_FRAMEWORK_DIR}" stapik-next)
endif()

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE stapik::core)