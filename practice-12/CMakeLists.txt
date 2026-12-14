add_library(registration STATIC
    src/httpclient.cpp
    src/registrationwindow.cpp
)
target_include_directories(registration PUBLIC src)
target_link_libraries(registration PUBLIC Qt6::Widgets Qt6::Network)

qt_add_executable(practice12 WIN32 src/main.cpp)
target_link_libraries(practice12 PRIVATE registration)

if(BUILD_TESTING)
    find_package(Python3 QUIET COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_executable(registration_flow tests/registration_flow.cpp)
        target_link_libraries(registration_flow PRIVATE registration)
        add_test(NAME registration_flow COMMAND registration_flow
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/src/server.py"
        )
        set_tests_properties(registration_flow PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
            TIMEOUT 25
        )
    endif()
endif()
