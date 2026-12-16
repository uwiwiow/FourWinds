cmake_minimum_required(VERSION 4.4)
project(fourwinds C)

set(CMAKE_C_STANDARD 23)
find_package(raylib REQUIRED)

add_executable(fourwinds src/main.c)
target_link_libraries(fourwinds raylib m)