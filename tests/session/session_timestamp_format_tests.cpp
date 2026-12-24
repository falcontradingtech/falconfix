// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#include <gtest/gtest.h>

#include <falconfix/session/session_id.h>
#include <falconfix/utils/fast_buffer.h>
#include <falconfix/utils/utc_timestamp.h>

#include <falconfix/fix44/engine/session.h>
#include <falconfix/fix44/messages/Heartbeat.h>

#include <string_view>

namespace {

std::string_view extractTagValue(std::string_view fixMessage, std::string_view tagPrefix) {
    const auto pos = fixMessage.find(tagPrefix);
    if (pos == std::string_view::npos) {
        return {};
    }

    const auto valueBegin = pos + tagPrefix.size();
    const auto valueEnd = fixMessage.find('\x01', valueBegin);
    if (valueEnd == std::string_view::npos) {
        return {};
    }

    return fixMessage.substr(valueBegin, valueEnd - valueBegin);
}

} // namespace

TEST(FIXSessionTests, TimestampSerializationRespectsMillisecondsInTimeStampSetting) {
    const falconfix::SessionID sid("FIX.4.4", "CLIENT_TS", "SERVER_TS");

    fix44::messages::Heartbeat withMilliseconds;
    ASSERT_TRUE(falconfix::prepareOutbound<fix44::engine::Dialect>(withMilliseconds, 1, sid).ok());

    falconfix::FastBuffer withMillisecondsBuffer;
    ASSERT_TRUE(withMilliseconds.toString(withMillisecondsBuffer, true).ok());

    const auto sendingTimeWithMilliseconds = extractTagValue(withMillisecondsBuffer.view(), "52=");
    ASSERT_FALSE(sendingTimeWithMilliseconds.empty());
    EXPECT_EQ(sendingTimeWithMilliseconds.size(), 21U);
    EXPECT_GT(falconfix::parseUtcTimestamp(sendingTimeWithMilliseconds.data(),
                                           sendingTimeWithMilliseconds.data() + sendingTimeWithMilliseconds.size()), 0);

    fix44::messages::Heartbeat withoutMilliseconds;
    ASSERT_TRUE(falconfix::prepareOutbound<fix44::engine::Dialect>(withoutMilliseconds, 1, sid).ok());

    falconfix::FastBuffer withoutMillisecondsBuffer;
    ASSERT_TRUE(withoutMilliseconds.toString(withoutMillisecondsBuffer, false).ok());

    const auto sendingTimeWithoutMilliseconds = extractTagValue(withoutMillisecondsBuffer.view(), "52=");
    ASSERT_FALSE(sendingTimeWithoutMilliseconds.empty());
    EXPECT_EQ(sendingTimeWithoutMilliseconds.size(), 17U);
    EXPECT_GT(falconfix::parseUtcTimestamp(sendingTimeWithoutMilliseconds.data(),
                                           sendingTimeWithoutMilliseconds.data() + sendingTimeWithoutMilliseconds.size()), 0);
}
