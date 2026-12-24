# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
cmake_minimum_required(VERSION 3.21)

# ------------------------------------------------------------------------------
# cmake policy settings
# ------------------------------------------------------------------------------

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

# ------------------------------------------------------------------------------
# Configure vcpkg before project()
# ------------------------------------------------------------------------------

# The dependencies come from vcpkg when VCPKG_ROOT is set, and from the system (or CMAKE_PREFIX_PATH) when it is not.
if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "vcpkg toolchain file")
endif()

# On macOS vcpkg picks the triplet of the machine (arm64-osx or x64-osx).
if(NOT DEFINED VCPKG_TARGET_TRIPLET)
    if(WIN32)
        set(VCPKG_TARGET_TRIPLET "x64-windows"
            CACHE STRING "vcpkg target triplet")
    elseif(UNIX AND NOT APPLE)
        set(VCPKG_TARGET_TRIPLET "x64-linux"
            CACHE STRING "vcpkg target triplet")
    endif()
endif()

# ------------------------------------------------------------------------------
# Project definition
# ------------------------------------------------------------------------------

project(FalconFix VERSION 0.9.0 LANGUAGES CXX)

# ------------------------------------------------------------------------------
# C++ standard
# ------------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ------------------------------------------------------------------------------
# Diagnostics
# ------------------------------------------------------------------------------

message(STATUS "CMake generator       : ${CMAKE_GENERATOR}")
message(STATUS "Compiler              : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "CMAKE_TOOLCHAIN_FILE  : ${CMAKE_TOOLCHAIN_FILE}")
message(STATUS "VCPKG_TARGET_TRIPLET  : ${VCPKG_TARGET_TRIPLET}")

# ------------------------------------------------------------------------------
# Build options
# ------------------------------------------------------------------------------

# On by default only when this is the project being built, and not a part of another one (FetchContent).
option(FALCONFIX_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(FALCONFIX_BUILD_BENCHMARKS "Build the benchmarks" ${PROJECT_IS_TOP_LEVEL})
option(FALCONFIX_BUILD_EXAMPLES "Build the examples" ${PROJECT_IS_TOP_LEVEL})
option(FALCONFIX_CODE_COVERAGE "Measure the code coverage" OFF)
option(FALCONFIX_NATIVE_ARCH "Optimize for the CPU of this machine: the result may not run on another one" OFF)

# ------------------------------------------------------------------------------
# Code coverage instrumentation
# Note: OpenCppCoverage works standalone, no special compile flags needed
# But debug info (/Z7) helps with coverage accuracy
# ------------------------------------------------------------------------------

if(FALCONFIX_CODE_COVERAGE)
    if(MSVC)
        # Debug information for coverage
        add_compile_options(/Z7) # inside the object, where ccache keeps it

        # Required by Visual Studio Native C++ Code Coverage
        add_link_options(/PROFILE)

        message(STATUS "Code coverage enabled for MSVC (/Z7 /PROFILE)")
    else()
        add_compile_options(--coverage -fprofile-arcs -ftest-coverage)
        add_link_options(--coverage)

        message(STATUS "Code coverage enabled with GCC/Clang instrumentation")
    endif()
endif()

# ------------------------------------------------------------------------------
# Release optimizations
# ------------------------------------------------------------------------------

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        add_compile_options(/O2 /DNDEBUG /utf-8)
        add_link_options(/OPT:REF /OPT:ICF)
    else()
        add_compile_options(-O3 -DNDEBUG)
        if(FALCONFIX_NATIVE_ARCH)
            add_compile_options(-march=native)
        endif()
        add_link_options(-flto)
    endif()
else()
    if(MSVC)
        add_compile_options(/utf-8)
    endif()
endif()

# ------------------------------------------------------------------------------
# Dependencies
# ------------------------------------------------------------------------------

if(FALCONFIX_BUILD_TESTS)
    find_package(GTest CONFIG REQUIRED)
endif()
if(FALCONFIX_BUILD_BENCHMARKS)
    find_package(benchmark CONFIG REQUIRED)
endif()
find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(Boost REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

# ------------------------------------------------------------------------------
# Project modules
# ------------------------------------------------------------------------------

include(cmake/AddTest.cmake)
include(cmake/AddBenchmark.cmake)
include(cmake/FalconfixDictionary.cmake)

# ------------------------------------------------------------------------------
# Projects
# ------------------------------------------------------------------------------

add_subdirectory(src)

# For falconfix_add_dictionary in the project that uses this one, as in the installed package.
set(FALCONFIX_TEMPLATES_DIR "${PROJECT_SOURCE_DIR}/falcongen/templates" CACHE INTERNAL "The XML of each FIX version")

if(FALCONFIX_BUILD_TESTS OR FALCONFIX_BUILD_BENCHMARKS OR FALCONFIX_BUILD_EXAMPLES)
    include(cmake/Dictionaries.cmake)

    # What links with every dictionary of the build.
    get_property(names GLOBAL PROPERTY FALCONFIX_DICTIONARIES)
    list(TRANSFORM names PREPEND "falconfix::" OUTPUT_VARIABLE FALCONFIX_DICTIONARY_LIBRARIES)
endif()

if(FALCONFIX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
if(FALCONFIX_BUILD_BENCHMARKS)
    add_subdirectory(benchmark)
endif()
if(FALCONFIX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
if(PROJECT_IS_TOP_LEVEL)
    include(cmake/FalconfixPackage.cmake)
endif()
