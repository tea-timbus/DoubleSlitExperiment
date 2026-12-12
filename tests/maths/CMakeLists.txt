add_executable(dse_maths_tests
    compare_test.cpp
)
target_link_libraries(dse_maths_tests PRIVATE dse_maths GTest::gtest_main)
dse_enable_warnings(dse_maths_tests)
gtest_discover_tests(dse_maths_tests PROPERTIES LABELS maths)
