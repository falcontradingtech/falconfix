// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <string>

#if defined(FALCONFIX_ENABLE_FIX44)
#include <falconfix/fix44/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix44::Protocol;
    using TestMessage = fix44::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX43)
#include <falconfix/fix43/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix43::Protocol;
    using TestMessage = fix43::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX42)
#include <falconfix/fix42/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix42::Protocol;
    using TestMessage = fix42::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX41)
#include <falconfix/fix41/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix41::Protocol;
    using TestMessage = fix41::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX40)
#include <falconfix/fix40/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix40::Protocol;
    using TestMessage = fix40::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX50)
#include <falconfix/fix50/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix50::Protocol;
    using TestMessage = fix50::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX50SP1)
#include <falconfix/fix50sp1/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix50::Protocol;
    using TestMessage = fix50::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#elif defined(FALCONFIX_ENABLE_FIX50SP2)
#include <falconfix/fix50sp2/messages/MarketDataIncrementalRefresh.h>
namespace app_test_support
{
    using TestProtocol = fix50::Protocol;
    using TestMessage = fix50::messages::MarketDataIncrementalRefresh;
} // namespace app_test_support
#else
#error "No supported FIX version enabled for app_test"
#endif

namespace app_test_support
{

    inline std::string beginString()
    {
        return std::string(TestProtocol::BEGIN_STRING);
    }

    // With what the message asks for: an entry of the group.
    template<typename Message = TestMessage>
    Message testMessage()
    {
        Message message;
        if constexpr (requires { message.getRefMDIncGrp(); })
        {
            message.getRefMDIncGrp().getRefNoMDEntriesGroup().emplace_back().setMDUpdateAction('0');
        }
        else
        {
            message.getRefNoMDEntriesGroup().emplace_back().setMDUpdateAction('0');
        }
        return message;
    }

} // namespace app_test_support
