# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# What the hand-written code and the generated one share: the headers of src/include.
add_library(falconfix_core INTERFACE)
target_include_directories(falconfix_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(falconfix_core INTERFACE spdlog::spdlog fmt::fmt)
if(FALCONFIX_BUILD_TESTS)
    # In every library: it changes the virtual functions of SessionBase.
    target_compile_definitions(falconfix_core INTERFACE FALCONFIX_ENABLE_TEST_API=1)
endif()

add_subdirectory(cpp)
