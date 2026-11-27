cmake_minimum_required(VERSION 3.29)
project(CHIP_Box)

set(CMAKE_CXX_STANDARD 20)

add_executable(CHIP_Box src/main.cpp
        src/core/Chip8.cpp
        src/core/Chip8.hpp)
