add_executable(dse_services_tests
    physical_constants_test.cpp
)
target_link_libraries(dse_services_tests PRIVATE dse_services GTest::gtest_main)
dse_enable_warnings(dse_services_tests)
gtest_discover_tests(dse_services_tests PROPERTIES LABELS services)
