cmake_minimum_required(VERSION 3.15)
project(matrix-heatmap-c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(heatmap src/main.c)

if(MSVC)
    target_compile_options(heatmap PRIVATE /W4 /utf-8)
else()
    target_compile_options(heatmap PRIVATE -Wall -Wextra -pedantic -g)
endif()