add_executable(nbody_tests test_harness.cpp units_test.cpp vec3_test.cpp)
target_include_directories(nbody_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(nbody_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(nbody_tests)
