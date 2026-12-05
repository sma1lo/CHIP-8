cmake_minimum_required(VERSION 3.29)
project(CHIP-8)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -static")

FetchContent_Declare(
        SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG        release-2.30.8
        GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(SDL2)

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/core/Chip8.cpp
        src/core/Chip8.hpp
        src/platform/Platform.cpp
        src/platform/Platform.hpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2main SDL2::SDL2-static)
