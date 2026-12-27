cmake_minimum_required(VERSION 3.21)

project(nbody LANGUAGES CXX)

enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # lets clangd understand your project


# Core simulation library (headers and sources live in src/nbody_core).
add_library(nbody_core STATIC
    src/nbody_core/nbody_core.cpp
)

target_include_directories(nbody_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/nbody_core
)

add_executable(nbody src/main.cpp)
target_link_libraries(nbody PRIVATE nbody_core)

if(MSVC)
    target_compile_options(nbody_core PRIVATE /W4)
    target_compile_options(nbody PRIVATE /W4)
else()
    target_compile_options(nbody_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(nbody PRIVATE -Wall -Wextra -Wpedantic)
endif()

#fetchcontent_declare declares the content population
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)

#prevents compiler linker errors
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
#fetchcontent_makeavailable ensures the dependencies have been populated 
FetchContent_MakeAvailable(googletest)

add_executable(
    first_test
    tests/first_test.cc
)
target_include_directories(first_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(
    first_test
    GTest::gtest_main
)
include(GoogleTest)
gtest_discover_tests(first_test)

if(PROJECT_IS_TOP_LEVEL)
    add_subdirectory(tests)
endif()