# Set up
cmake_minimum_required(VERSION 3.16)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(EnPassant LANGUAGES C CXX)

# Build

find_package(imgui CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(EnPassant
    src/main.cpp
)

target_link_libraries(EnPassant PRIVATE imgui::imgui OpenGL::GL)
