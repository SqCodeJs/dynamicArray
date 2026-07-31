cmake_minimum_required(VERSION 3.16)
project(DynamicArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(main ${SOURCES}
    "${CMAKE_SOURCE_DIR}/tests/test_utils.cpp"
    "${CMAKE_SOURCE_DIR}/tests/DynamicArrayTest.cpp"
    "${CMAKE_SOURCE_DIR}/tests/test_runner.cpp")
target_include_directories(main PRIVATE include tests)
target_compile_options(main PRIVATE -Wall -Wextra)
