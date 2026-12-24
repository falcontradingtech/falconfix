# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# The engine: everything written by hand. A program links with it and with the dictionaries it speaks:
#   target_link_libraries(my_app PRIVATE falconfix::client falconfix::fix44)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/cpp/*.cpp")
add_library(falconfix STATIC ${sources})
add_library(falconfix::client ALIAS falconfix)
set_target_properties(falconfix PROPERTIES EXPORT_NAME client DEBUG_POSTFIX d)
target_compile_features(falconfix PUBLIC cxx_std_20)
target_include_directories(falconfix PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include>")
target_link_libraries(falconfix PUBLIC
    Boost::boost fmt::fmt OpenSSL::SSL OpenSSL::Crypto spdlog::spdlog Threads::Threads)
if(APPLE)
    # The time zones of the session schedule (session/session_time.h).
    target_link_libraries(falconfix PUBLIC "-framework CoreFoundation")
endif()
if(FALCONFIX_BUILD_TESTS)
    # Public: it changes the virtual functions of SessionBase.
    target_compile_definitions(falconfix PUBLIC FALCONFIX_ENABLE_TEST_API=1)
endif()
