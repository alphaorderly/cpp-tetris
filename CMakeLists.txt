cmake_minimum_required(VERSION 3.16)
project(tetris CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(glfw3 REQUIRED)
find_package(glad REQUIRED)
find_package(fmt REQUIRED)

add_executable(tetris src/main.cpp)

target_link_libraries(tetris PRIVATE glfw glad::glad fmt::fmt)