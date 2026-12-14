add_executable(practice10 src/main.cpp)

if(BUILD_TESTING)
    add_test(NAME practice10_functions COMMAND practice10)
    set_tests_properties(practice10_functions PROPERTIES
        PASS_REGULAR_EXPRESSION [[square\(\) = 4]]
    )
endif()
