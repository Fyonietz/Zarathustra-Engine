cmake_minimum_required(VERSION 3.15)

project(Zarathustra)

# Set output dir to root of project
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler settings
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Libraries
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)

# Manual include for GLEW (since there's no find_package by default)
include_directories(/usr/include/GL)

# Add include directories
include_directories(
    ${SDL2_INCLUDE_DIRS}
    ${OPENGL_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/libs/imgui
    ${CMAKE_SOURCE_DIR}/libs/imgui/backends
    ${CMAKE_SOURCE_DIR}/engine
    ${CMAKE_SOURCE_DIR}/engine/core
    ${CMAKE_SOURCE_DIR}/engine/rendering
    ${CMAKE_SOURCE_DIR}/engine/gui
)

# Source files
file(GLOB_RECURSE IMGUI_SRC "libs/imgui/*.cpp")
file(GLOB_RECURSE BACKENDS_SRC "libs/imgui/backends/*.cpp")
file(GLOB_RECURSE CORE_SRC "engine/core/*.cpp")
file(GLOB_RECURSE RENDER_SRC "engine/rendering/*.cpp")
file(GLOB_RECURSE GUI_SRC "engine/gui/*.cpp")

add_executable(
    ${PROJECT_NAME}
    main.cpp
    ${IMGUI_SRC}
    ${BACKENDS_SRC}
    ${CORE_SRC}
    ${RENDER_SRC}
    ${GUI_SRC}
)

# Link libraries manually (important!)
target_link_libraries(${PROJECT_NAME}
    SDL2
    SDL2main
    GLEW
    GL
)

