add_executable(nbody_tests test_harness.cpp)

target_link_libraries(nbody_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(nbody_tests)
