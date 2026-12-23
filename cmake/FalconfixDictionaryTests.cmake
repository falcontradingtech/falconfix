# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# falconfix_add_dictionary_tests(<name>)
#
# Generates the tests of a dictionary already added with falconfix_add_dictionary, and makes the executables
# <name>_components_tests and <name>_utils_tests of them. The samples are in the library falconfix_<name>_samples, and the
# files of all the tests in the global property FALCONFIX_DICTIONARY_TESTS, for all_tests.
function(falconfix_add_dictionary_tests name)
    get_target_property(folder falconfix_${name} FALCONFIX_FOLDER)
    get_target_property(arguments falconfix_${name} FALCONFIX_ARGUMENTS)
    _falconfix_run_generator(${name} "${FALCONFIX_ROOT_DIR}/tests/generators" generate_tests.py ${arguments})

    add_library(falconfix_${name}_samples INTERFACE)
    target_include_directories(falconfix_${name}_samples INTERFACE "${folder}/tests/include")

    file(GLOB_RECURSE all_sources "${folder}/tests/*.cpp")
    set_property(GLOBAL APPEND PROPERTY FALCONFIX_DICTIONARY_TESTS ${all_sources})

    include(GoogleTest)
    foreach(part IN ITEMS components utils)
        file(GLOB sources "${folder}/tests/${part}/*.cpp")
        if(sources)
            add_executable(${name}_${part}_tests ${sources} "${FALCONFIX_ROOT_DIR}/tests/main.cpp")
            target_link_libraries(${name}_${part}_tests PRIVATE GTest::gtest falconfix::${name} falconfix_${name}_samples)
            gtest_discover_tests(${name}_${part}_tests)
        endif()
    endforeach()
endfunction()
