# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
enable_testing()

# Define FALCONFIX_TESTS for all targets compiled under tests/
# This disables real logging during tests (compile-time, not runtime)
add_compile_definitions(FALCONFIX_TESTS)

include_directories(${CMAKE_CURRENT_SOURCE_DIR} support)

# The XML of a counterparty: a small dictionary, only for the tests.
falconfix_add_dictionary(fix43 dictionaries/FIX43.xml)
list(APPEND FALCONFIX_DICTIONARY_LIBRARIES falconfix::fix43)

# The tests of the generated code are generated too, for each dictionary of the build.
include("${PROJECT_SOURCE_DIR}/cmake/FalconfixDictionaryTests.cmake")
get_property(names GLOBAL PROPERTY FALCONFIX_DICTIONARIES)
foreach(name IN LISTS names)
    falconfix_add_dictionary_tests(${name})
    list(APPEND FALCONFIX_DICTIONARY_LIBRARIES falconfix_${name}_samples)
endforeach()

add_subdirectory(app)
add_subdirectory(codec)
add_subdirectory(config)
add_subdirectory(connection)
add_subdirectory(falcongen)
add_subdirectory(logger)
add_subdirectory(multiversion)
add_subdirectory(session)
add_subdirectory(socket)
add_subdirectory(store)
add_subdirectory(utils)

add_test_custom("all_tests" falconfix::client ${FALCONFIX_DICTIONARY_LIBRARIES})
get_property(generated_tests GLOBAL PROPERTY FALCONFIX_DICTIONARY_TESTS)
target_sources(all_tests PRIVATE ${generated_tests})

add_custom_command(TARGET all_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${PROJECT_SOURCE_DIR}/tests/socket/certs/server.crt
        $<TARGET_FILE_DIR:all_tests>

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${PROJECT_SOURCE_DIR}/tests/socket/certs/server.key
        $<TARGET_FILE_DIR:all_tests>
)

# The examples say what is wrong with the INI and end, instead of starting without it.
if(FALCONFIX_BUILD_EXAMPLES)
    foreach(example IN ITEMS fix42_server fix42_client fix44_server fix44_client multi_server multi_client)
        add_test(NAME example.${example}.without_ini COMMAND example_${example} there_is_no_such_file.ini)
        set_tests_properties(example.${example}.without_ini PROPERTIES PASS_REGULAR_EXPRESSION "unable to open file" TIMEOUT 60)
    endforeach()
endif()
