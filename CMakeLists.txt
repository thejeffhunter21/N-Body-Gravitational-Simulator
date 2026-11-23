cmake_minimum_required(VERSION 3.20)

project(nbody LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(nbody src/main.cpp)

if(MSVC)
    target_compile_options(nbody PRIVATE /W4)
else()
    target_compile_options(nbody PRIVATE -Wall -Wextra -Wpedantic)
endif()
