cmake_minimum_required(VERSION 3.10)
project(TP1)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -pedantic -g")

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build)

file(GLOB TEST_INPUT_FILES ${CMAKE_CURRENT_SOURCE_DIR}/tests/input/test_*.txt)
foreach(TEST_FILE ${TEST_INPUT_FILES})
    get_filename_component(FILE_NAME ${TEST_FILE} NAME)
    configure_file(${TEST_FILE} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${FILE_NAME} COPYONLY)
endforeach()

set(SRC_FILES ${SRC_DIR}/main.c ${SRC_DIR}/automata.c ${SRC_DIR}/palabras.c)

add_executable(afd ${SRC_FILES})
target_include_directories(afd PRIVATE ${INCLUDE_DIR})