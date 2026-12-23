# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
cmake_minimum_required(VERSION 3.16)

# ------------------------------------------------------------------------------
# cmake policy settings
# ------------------------------------------------------------------------------

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

# ------------------------------------------------------------------------------
# Configure vcpkg before project()
# ------------------------------------------------------------------------------

if(DEFINED ENV{VCPKG_ROOT})
    if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
        set(CMAKE_TOOLCHAIN_FILE
            "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
            CACHE STRING "vcpkg toolchain file")
    endif()
else()
    message(FATAL_ERROR "VCPKG_ROOT environment variable is not defined.")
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

project(FalconFix LANGUAGES CXX)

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

option(FALCONFIX_BUILD_TESTS "Build unit tests" ON)
option(FALCONFIX_BUILD_BENCHMARKS "Build benchmark targets" ON)
option(FALCONFIX_CODE_COVERAGE "Enable code coverage instrumentation" ON)

# ------------------------------------------------------------------------------
# Testing support
# ------------------------------------------------------------------------------

include(CTest)
enable_testing()

# ------------------------------------------------------------------------------
# Code coverage instrumentation
# Note: OpenCppCoverage works standalone, no special compile flags needed
# But debug info (/Zi) helps with coverage accuracy
# ------------------------------------------------------------------------------

if(FALCONFIX_CODE_COVERAGE)
    if(MSVC)
        # Debug information for coverage
        add_compile_options(/Zi)

        # Required by Visual Studio Native C++ Code Coverage
        add_link_options(/PROFILE)

        message(STATUS "Code coverage enabled for MSVC (/Zi /PROFILE)")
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
        if(NOT APPLE)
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

find_package(GTest CONFIG REQUIRED)
find_package(benchmark CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(Boost REQUIRED)
find_package(OpenSSL REQUIRED)

include(CTest)
enable_testing()

# ------------------------------------------------------------------------------
# Project modules
# ------------------------------------------------------------------------------

include(cmake/AddApp.cmake)
include(cmake/AddLib.cmake)
include(cmake/AddTest.cmake)
include(cmake/AddBenchmark.cmake)
include(cmake/FalconfixDictionary.cmake)

# ------------------------------------------------------------------------------
# Include Dirs
# ------------------------------------------------------------------------------

include_directories(src)
include_directories(src/include)
include_directories(tests/support)
include_directories(benchmark/support)
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${OPENSSL_INCLUDE_DIR})

# ------------------------------------------------------------------------------
# Add projects
# ------------------------------------------------------------------------------

add_subdirectory(src)

set(FALCONFIX_DICTIONARIES_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Dictionaries.cmake"
    CACHE FILEPATH "The CMake file that adds the FIX dictionaries")
include("${FALCONFIX_DICTIONARIES_FILE}")

# What links with every dictionary of the build.
get_property(names GLOBAL PROPERTY FALCONFIX_DICTIONARIES)
list(TRANSFORM names PREPEND "falconfix::" OUTPUT_VARIABLE FALCONFIX_DICTIONARY_LIBRARIES)

add_subdirectory(apps)
if(FALCONFIX_BUILD_TESTS)
    add_subdirectory(tests)
endif()
if(FALCONFIX_BUILD_BENCHMARKS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/benchmark")
    add_subdirectory(benchmark)
endif()
