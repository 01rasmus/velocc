cmake_minimum_required(VERSION 3.18)
project(velocc C)
set(CMAKE_C_STANDARD 99)

set(BINARY "velocc")

# directories
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")

# src
file(GLOB_RECURSE SRC "${SRC_DIR}/*.c")

# executable
add_executable(${BINARY} ${SRC})
target_link_libraries(${BINARY} m)