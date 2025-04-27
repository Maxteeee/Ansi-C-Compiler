cmake_minimum_required(VERSION 3.10)
project(TP1)

set(CMAKE_C_STANDARD 99)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build)

set(SRC_FILES
${SRC_DIR}/main.c
)

include_directories(${SRC_DIR})
include_directories(${INCLUDE_DIR})

# add_executable(... ${SRC_FILES})