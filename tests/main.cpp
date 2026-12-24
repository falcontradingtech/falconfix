// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>
#include <falconfix/logger/log_factory.h>

#include <cstdlib>

int main(int argc, char **argv) {
    if (std::getenv("FALCONFIX_TEST_LOG") == nullptr) {
        falconfix::LogFactory::disableLogging();
    }
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
