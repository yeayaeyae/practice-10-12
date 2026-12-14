add_executable(practice11 src/main.cpp)

if(BUILD_TESTING)
    add_test(NAME practice11_pointers COMMAND practice11)
    set_tests_properties(practice11_pointers PROPERTIES
        PASS_REGULAR_EXPRESSION [[After writing through the pointer: \*p = 10, value = 10]]
    )
endif()
