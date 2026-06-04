##
## EPITECH PROJECT, 2026
## CMakeLists
## File description:
## CMakeLists for Stone Analysis
##

cmake_minimum_required(VERSION 3.14...3.27)

project(stone_analysis VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(TESTS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests)

set(SOURCES
    ${SRC_DIR}/WavFile.cpp
    ${SRC_DIR}/DFT.cpp
    ${SRC_DIR}/Mode.cpp
)

add_executable(stone_analysis
    ${SRC_DIR}/main.cpp
    ${SOURCES}
)

set_target_properties(stone_analysis PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(stone_analysis PUBLIC
    ${INCLUDE_DIR}
)

target_compile_options(stone_analysis PRIVATE
    -Wall -Wextra
)

add_executable(tests_wavfile
    ${TESTS_DIR}/test_wavfile.cpp
    ${SOURCES}
)

target_include_directories(tests_wavfile PUBLIC
    ${INCLUDE_DIR}
)
