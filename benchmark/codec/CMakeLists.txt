# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# The messages read by the benchmark are the samples of the generated tests.
if(TARGET falconfix_fix44_samples)
    add_benchmark_custom(codec_bench falconfix::client falconfix::fix44 falconfix_fix44_samples)
endif()
