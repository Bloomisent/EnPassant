# Set up
cmake_minimum_required(VERSION 3.16)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(SpaceSim2 LANGUAGES C CXX)

# Build

find_package(glm REQUIRED)
find_package(SDL2 REQUIRED)

add_executable(quist
    src/main.cpp
    src/isrc/handler.cpp
    src/isrc/shader.cpp
    src/isrc/mesh.cpp
    src/isrc/primitives.cpp
    third_party/glad/src/glad.c
)
target_include_directories(quist PRIVATE third_party/glad/include)
target_link_libraries(quist PRIVATE SDL2::SDL2 SDL2::SDL2main glm::glm ${CMAKE_DL_LIBS})
