cmake_minimum_required(VERSION 3.20)

project(nbody LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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
