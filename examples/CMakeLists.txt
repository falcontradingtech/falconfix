# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# The examples: a server and a client that talk to each other. The same file builds them in two places:
# - in the repository, with the rest, where each pair also runs as the test example.<folder>;
# - from the installed package, as a project of its own, the way your project will be:
#     cmake -S <package>/share/falconfix/examples -B build -DCMAKE_PREFIX_PATH=<package>
cmake_minimum_required(VERSION 3.21)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    project(falconfix_examples LANGUAGES CXX)
    find_package(falconfix REQUIRED)
    falconfix_add_dictionary(fix42 "${FALCONFIX_TEMPLATES_DIR}/FIX42.xml")
    falconfix_add_dictionary(fix44 "${FALCONFIX_TEMPLATES_DIR}/FIX44.xml")
    enable_testing()
endif()

# add_example(<folder> <dictionary>...)
function(add_example folder)
    list(TRANSFORM ARGN PREPEND "falconfix::" OUTPUT_VARIABLE dictionaries)
    foreach(side IN ITEMS server client)
        add_executable(example_${folder}_${side} ${folder}/${side}.cpp)
        target_link_libraries(example_${folder}_${side} PRIVATE falconfix::client ${dictionaries})
    endforeach()
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_test(NAME example.${folder}
        COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/run_pair.py"
            $<TARGET_FILE:example_${folder}_server> $<TARGET_FILE:example_${folder}_client>
            "${CMAKE_CURRENT_SOURCE_DIR}/${folder}")
    set_tests_properties(example.${folder} PROPERTIES TIMEOUT 60)
endfunction()

add_example(fix42 fix42)
add_example(fix44 fix44)
add_example(multi fix42 fix44)
