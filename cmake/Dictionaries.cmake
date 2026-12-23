# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# The FIX dictionaries of the build, one library for each (FalconfixDictionary.cmake). The tests add a small one of their
# own, tests/dictionaries/FIX43.xml.
falconfix_add_dictionary(fix42 "falcongen/templates/FIX42.xml")
falconfix_add_dictionary(fix44 "falcongen/templates/FIX44.xml")
