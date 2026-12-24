// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>
#include <thread>

#include <falconfix/utils/tick_clock.h>

using falconfix::TickClock;
using namespace std::chrono_literals;

TEST(TickClockTests, TheMillisecondsGoForward) {
    const uint64_t before = TickClock::getTickCount();
    std::this_thread::sleep_for(60ms); // more than one tick of any system
    const uint64_t elapsed = TickClock::getTickCount() - before;
    EXPECT_GE(elapsed, 30u);
    EXPECT_LT(elapsed, 60'000u);
}

TEST(TickClockTests, TheNanosecondsGoForward) {
    const uint64_t before = TickClock::getTickCountNS();
    std::this_thread::sleep_for(20ms);
    const uint64_t elapsed = TickClock::getTickCountNS() - before;
    EXPECT_GE(elapsed, 15'000'000u);
    EXPECT_LT(elapsed, 60'000'000'000u);
}
