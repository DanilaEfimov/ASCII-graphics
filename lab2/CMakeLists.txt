cmake_minimum_required(VERSION 3.16)
project(lab2_motion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Системный SDL2 (Debian/Ubuntu: libsdl2-dev, Arch: `pacman -S sdl2`), иначе скачиваем с GitHub
find_package(SDL2 QUIET)
if(NOT SDL2_FOUND)
    message(STATUS "System SDL2 not found, fetching from GitHub")
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.9
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(SDL2)
endif()

add_executable(lab2
    src/main.cpp
    src/common.cpp
    src/kinematics.cpp
    src/oscillations.cpp
    src/rolling.cpp
)

if(TARGET SDL2::SDL2)
    target_link_libraries(lab2 PRIVATE SDL2::SDL2)
elseif(TARGET SDL2-static)
    target_link_libraries(lab2 PRIVATE SDL2-static)
else()
    target_include_directories(lab2 PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(lab2 PRIVATE ${SDL2_LIBRARIES})
endif()

if(TARGET SDL2::SDL2main)
    target_link_libraries(lab2 PRIVATE SDL2::SDL2main)
endif()

if(MSVC)
    target_compile_options(lab2 PRIVATE /W4 /utf-8)
else()
    target_compile_options(lab2 PRIVATE -Wall -Wextra -Wpedantic)
endif()
