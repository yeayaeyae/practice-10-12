cmake_minimum_required(VERSION 3.21)
project(ProgrammingPractices LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.3 REQUIRED COMPONENTS Widgets Network)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(practice10 practice10/main.cpp)
add_executable(practice11 practice11/main.cpp)

add_library(registration STATIC
    practice12/httpclient.cpp
    practice12/registrationwindow.cpp
)
target_include_directories(registration PUBLIC practice12)
target_link_libraries(registration PUBLIC Qt6::Widgets Qt6::Network)

qt_add_executable(practice12 WIN32 practice12/main.cpp)
target_link_libraries(practice12 PRIVATE registration)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME practice10_functions COMMAND practice10)
    set_tests_properties(practice10_functions PROPERTIES
        PASS_REGULAR_EXPRESSION [[square\(\) = 4]]
    )
    add_test(NAME practice11_pointers COMMAND practice11)
    set_tests_properties(practice11_pointers PROPERTIES
        PASS_REGULAR_EXPRESSION [[After writing through the pointer: \*p = 10, value = 10]]
    )

    find_package(Python3 QUIET COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_executable(registration_flow tests/registration_flow.cpp)
        target_link_libraries(registration_flow PRIVATE registration)
        add_test(NAME registration_flow COMMAND registration_flow
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/practice12/server.py"
        )
        set_tests_properties(registration_flow PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
            TIMEOUT 25
        )
    endif()
endif()
