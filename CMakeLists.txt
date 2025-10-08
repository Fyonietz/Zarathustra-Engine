CMAKE_MINIMUM_REQUIRED(VERSION 3.15)

project(Zarathustra)
#Set
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#Libs
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)
#Include
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(/usr/include/GL)

#Define File Path
file(GLOB_RECURSE CORE "engine/core/*.cpp")

add_executable(
  ${CMAKE_PROJECT_NAME}
  ${CORE}
)
