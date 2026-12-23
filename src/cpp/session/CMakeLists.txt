# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
add_lib_custom(falconfix_session STATIC falconfix_logger falconfix_config falconfix_core)

# The time zones of the session schedule (session/session_time.h).
if(APPLE)
    target_link_libraries(falconfix_session PUBLIC "-framework CoreFoundation")
endif()
