cmake_minimum_required(VERSION 3.16)

project(OpenGLLaboratory
    VERSION 1.0
    DESCRIPTION "Circle to diamond OpenGL animation"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

add_executable(opengl-lab
    src/main.cpp
    src/shape.cpp
    src/color.cpp
)

target_include_directories(opengl-lab PRIVATE src)

target_link_libraries(opengl-lab
    PRIVATE
        OpenGL::GL
        glfw
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(opengl-lab PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
