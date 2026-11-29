add_executable(stapik_core_tests error_test.cpp result_test.cpp money_test.cpp)

target_link_libraries(stapik_core_tests PRIVATE
        stapik::core
        GTest::gtest_main)
gtest_discover_tests(stapik_core_tests)