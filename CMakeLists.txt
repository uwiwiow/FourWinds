cmake_minimum_required(VERSION 4.4)
project(fourwinds C)

set(CMAKE_C_STANDARD 23)
find_package(raylib REQUIRED)

add_executable(fourwinds src/main.c
        src/core/game.c
        src/renderer/renderer.c
        src/controller/controller.c)

target_link_libraries(fourwinds raylib m)

target_include_directories(fourwinds PRIVATE
        src/core
        src/controller
        src/renderer
        src/renderer/assets
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(fourwinds PRIVATE -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(fourwinds PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
endif()