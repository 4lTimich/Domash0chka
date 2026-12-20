cmake_minimum_required(VERSION 3.16)
project(sort_homework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_SUPPRESS_REGENERATION true)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

set(SORT_LIB sort_lib)
add_subdirectory(sort)
add_subdirectory(benchmark)

enable_testing()
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../lib/googletest/CMakeLists.txt")
    message(FATAL_ERROR "Clone GoogleTest into lib/googletest (see instructions).")
endif()
add_subdirectory(../lib/googletest "${CMAKE_BINARY_DIR}/googletest")
add_subdirectory(test)
