##
## EPITECH PROJECT, 2026
## CMakeLists
## File description:
## CMakeLists for Stone Analysis
##

cmake_minimum_required(VERSION 3.14...3.27)

project(stoneanalysis VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(TESTS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests)

set(SOURCES
    ${SRC_DIR}/WavFile.cpp
)

add_executable(stoneanalysis
    ${SRC_DIR}/main.cpp
    ${SOURCES}
)

set_target_properties(stoneanalysis PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(stoneanalysis PUBLIC
    ${INCLUDE_DIR}
)

target_compile_options(stoneanalysis PRIVATE
    -Wall -Wextra
)

add_executable(tests_wavfile
    ${TESTS_DIR}/test_wavfile.cpp
    ${SOURCES}
)

target_include_directories(tests_wavfile PUBLIC
    ${INCLUDE_DIR}
)
