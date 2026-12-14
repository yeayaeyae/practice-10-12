cmake_minimum_required(VERSION 3.21)
project(ProgrammingPractices LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.3 REQUIRED COMPONENTS Widgets Network)

if(MSVC)
    add_compile_options(/utf-8)
endif()

if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
endif()

include(CTest)
add_subdirectory(practice-10)
add_subdirectory(practice-11)
add_subdirectory(practice-12)
