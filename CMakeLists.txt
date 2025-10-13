cmake_minimum_required(VERSION 3.28)
project(Zarathustra LANGUAGES CXX)

# Output binary in build/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

# Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Clear any system SFML paths to avoid conflicts
set(CMAKE_PREFIX_PATH "" CACHE STRING "Remove system SFML paths" FORCE)

# Find OpenGL - REQUIRED for ImGui-SFML
find_package(OpenGL REQUIRED)

# FetchContent to download SFML 3.0.2
include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

# Include your engine source directories
include_directories(
    ${CMAKE_SOURCE_DIR}/engine
    ${CMAKE_SOURCE_DIR}/engine/core
    ${CMAKE_SOURCE_DIR}/engine/rendering
    ${CMAKE_SOURCE_DIR}/engine/gui
    ${CMAKE_SOURCE_DIR}/libs/imgui
)

# Gather source files recursively
file(GLOB_RECURSE CORE_SRC "engine/core/*.cpp")
file(GLOB_RECURSE RENDER_SRC "engine/rendering/*.cpp")

# Explicitly list ImGui core source files and SFML backend only:
set(IMGUI_SOURCES
    libs/imgui/imgui.cpp
    libs/imgui/imgui_demo.cpp
    libs/imgui/imgui_draw.cpp
    libs/imgui/imgui_tables.cpp
    libs/imgui/imgui_widgets.cpp
    libs/imgui/imgui-SFML.cpp  # SFML backend integration
)

# Add executable target
add_executable(${PROJECT_NAME}
    main.cpp
    ${CORE_SRC}
    ${RENDER_SRC}
    ${IMGUI_SOURCES}
)

# Link SFML libraries from FetchContent
target_link_libraries(${PROJECT_NAME} PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    OpenGL::GL
)
