# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# falconfix_add_dictionary(<name> <xml> [CONFIG <ini>] [MESSAGES <message>...])
#
# Generates the C++ of a FIX dictionary into the build folder and makes the library falconfix::<name> of it:
#
#   falconfix_add_dictionary(fix44 "FIX44.xml")
#   target_link_libraries(my_app PRIVATE falconfix::client falconfix::fix44)
#
#   #include <falconfix/fix44/messages/NewOrderSingle.h>
#
# FALCONFIX_TEMPLATES_DIR is the folder with the XML of each version, for a dictionary with nothing of a broker:
#   falconfix_add_dictionary(fix44 "${FALCONFIX_TEMPLATES_DIR}/FIX44.xml")
#
# <name> is the one of the version of the XML: fix42, fix44. CONFIG is the INI with the size of the text fields
# (falcongen/README.md). MESSAGES keeps only these messages and the ones of the session.
#
# The code is generated when CMake runs, and CMake runs again by itself when the XML, the INI or the generator changes.
# Only the files with something different are written, so only they are compiled again.

# The same file serves this repository, a project that takes it with FetchContent, and the installed package, which sets
# FALCONFIX_GENERATOR_DIR (falconfixConfig.cmake).
if(NOT DEFINED FALCONFIX_GENERATOR_DIR)
    get_filename_component(FALCONFIX_GENERATOR_DIR "${CMAKE_CURRENT_LIST_DIR}/../falcongen" ABSOLUTE)
endif()
set_property(GLOBAL PROPERTY FALCONFIX_GENERATOR_DIR "${FALCONFIX_GENERATOR_DIR}")

function(falconfix_add_dictionary name xml)
    cmake_parse_arguments(ARG "" "CONFIG" "MESSAGES" ${ARGN})
    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "falconfix_add_dictionary(${name}): unknown arguments ${ARG_UNPARSED_ARGUMENTS}")
    endif()

    get_filename_component(xml "${xml}" ABSOLUTE)
    set(arguments "--xml-file=${xml}" "--output-dir=${PROJECT_BINARY_DIR}/generated")
    if(ARG_MESSAGES)
        string(REPLACE ";" "," messages "${ARG_MESSAGES}")
        list(APPEND arguments "--message-filter=${messages}")
    endif()
    set(config)
    set(config_argument)
    if(ARG_CONFIG)
        get_filename_component(config "${ARG_CONFIG}" ABSOLUTE)
        set(config_argument "--config=${config}")
    endif()

    set(folder "${PROJECT_BINARY_DIR}/generated/${name}")
    get_property(generator GLOBAL PROPERTY FALCONFIX_GENERATOR_DIR)
    _falconfix_run_generator(${name} "${generator}" falcon-gen.py
        ${arguments} --name=${name} ${config_argument})
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${xml}" ${config})

    file(GLOB_RECURSE sources "${folder}/src/*.cpp")
    add_library(falconfix_${name} STATIC ${sources})
    add_library(falconfix::${name} ALIAS falconfix_${name})
    string(TOUPPER "FALCONFIX_ENABLE_${name}" enable)
    target_compile_definitions(falconfix_${name} PUBLIC ${enable})
    target_include_directories(falconfix_${name} PUBLIC "${folder}/include")
    target_link_libraries(falconfix_${name} PUBLIC falconfix::client)

    # For falconfix_add_dictionary_tests, which generates the tests of the same code.
    set_target_properties(falconfix_${name} PROPERTIES FALCONFIX_FOLDER "${folder}" FALCONFIX_ARGUMENTS "${arguments}")
    set_property(GLOBAL APPEND PROPERTY FALCONFIX_DICTIONARIES ${name})
endfunction()

function(_falconfix_run_generator name folder script)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" -B "${folder}/${script}" ${ARGN}
        RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE output)
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "The code of the dictionary ${name} was not generated:\n${output}")
    endif()
    message(STATUS "FIX dictionary ${name}: ${script} done")

    file(GLOB_RECURSE generator CONFIGURE_DEPENDS "${folder}/*.py" "${folder}/*.yaml")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${generator})
endfunction()
