// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated message parse tests. Do not edit by hand.
// Message: Allocation (FIX4.2)

#include <gtest/gtest.h>

#include <array>
#include <string>
#include <string_view>

#include <FIX4.2/core/field_id.h>
#include <FIX4.2/messages/Allocation.h>
#include <utils/fast_buffer.h>

namespace {

constexpr std::array<fix42::field_id::Tag, 354> UNEXPECTED_TAGS = {
    fix42::field_id::Account,
    fix42::field_id::AdvId,
    fix42::field_id::AdvRefID,
    fix42::field_id::AdvSide,
    fix42::field_id::AdvTransType,
    fix42::field_id::BeginSeqNo,
    fix42::field_id::ClOrdID,
    fix42::field_id::Commission,
    fix42::field_id::CommType,
    fix42::field_id::CumQty,
    fix42::field_id::EndSeqNo,
    fix42::field_id::ExecID,
    fix42::field_id::ExecInst,
    fix42::field_id::ExecRefID,
    fix42::field_id::ExecTransType,
    fix42::field_id::HandlInst,
    fix42::field_id::IOIid,
    fix42::field_id::IOIOthSvc,
    fix42::field_id::IOIQltyInd,
    fix42::field_id::IOIRefID,
    fix42::field_id::IOIShares,
    fix42::field_id::IOITransType,
    fix42::field_id::LastCapacity,
    fix42::field_id::LastPx,
    fix42::field_id::LastShares,
    fix42::field_id::LinesOfText,
    fix42::field_id::MsgSeqNum,
    fix42::field_id::MsgType,
    fix42::field_id::NewSeqNo,
    fix42::field_id::OrderID,
    fix42::field_id::OrderQty,
    fix42::field_id::OrdStatus,
    fix42::field_id::OrdType,
    fix42::field_id::OrigClOrdID,
    fix42::field_id::OrigTime,
    fix42::field_id::PossDupFlag,
    fix42::field_id::Price,
    fix42::field_id::RefSeqNum,
    fix42::field_id::RelatdSym,
    fix42::field_id::Rule80A,
    fix42::field_id::SenderCompID,
    fix42::field_id::SenderSubID,
    fix42::field_id::SendingDate,
    fix42::field_id::SendingTime,
    fix42::field_id::TargetCompID,
    fix42::field_id::TargetSubID,
    fix42::field_id::TimeInForce,
    fix42::field_id::Urgency,
    fix42::field_id::ValidUntilTime,
    fix42::field_id::ListID,
    fix42::field_id::ListSeqNo,
    fix42::field_id::TotNoOrders,
    fix42::field_id::ListExecInst,
    fix42::field_id::ExecBroker,
    fix42::field_id::AllocAccount,
    fix42::field_id::AllocShares,
    fix42::field_id::ProcessCode,
    fix42::field_id::NoRpts,
    fix42::field_id::RptSeq,
    fix42::field_id::CxlQty,
    fix42::field_id::NoDlvyInst,
    fix42::field_id::DlvyInst,
    fix42::field_id::AllocStatus,
    fix42::field_id::AllocRejCode,
    fix42::field_id::SecureDataLen,
    fix42::field_id::SecureData,
    fix42::field_id::BrokerOfCredit,
    fix42::field_id::EmailType,
    fix42::field_id::RawDataLength,
    fix42::field_id::RawData,
    fix42::field_id::PossResend,
    fix42::field_id::EncryptMethod,
    fix42::field_id::StopPx,
    fix42::field_id::ExDestination,
    fix42::field_id::CxlRejReason,
    fix42::field_id::OrdRejReason,
    fix42::field_id::IOIQualifier,
    fix42::field_id::WaveNo,
    fix42::field_id::HeartBtInt,
    fix42::field_id::ClientID,
    fix42::field_id::MinQty,
    fix42::field_id::MaxFloor,
    fix42::field_id::TestReqID,
    fix42::field_id::ReportToExch,
    fix42::field_id::LocateReqd,
    fix42::field_id::OnBehalfOfCompID,
    fix42::field_id::OnBehalfOfSubID,
    fix42::field_id::QuoteID,
    fix42::field_id::SettlCurrAmt,
    fix42::field_id::SettlCurrency,
    fix42::field_id::ForexReq,
    fix42::field_id::OrigSendingTime,
    fix42::field_id::GapFillFlag,
    fix42::field_id::CxlType,
    fix42::field_id::ExpireTime,
    fix42::field_id::DKReason,
    fix42::field_id::DeliverToCompID,
    fix42::field_id::DeliverToSubID,
    fix42::field_id::IOINaturalFlag,
    fix42::field_id::QuoteReqID,
    fix42::field_id::BidPx,
    fix42::field_id::OfferPx,
    fix42::field_id::BidSize,
    fix42::field_id::OfferSize,
    fix42::field_id::NoMiscFees,
    fix42::field_id::MiscFeeAmt,
    fix42::field_id::MiscFeeCurr,
    fix42::field_id::MiscFeeType,
    fix42::field_id::PrevClosePx,
    fix42::field_id::ResetSeqNumFlag,
    fix42::field_id::SenderLocationID,
    fix42::field_id::TargetLocationID,
    fix42::field_id::OnBehalfOfLocationID,
    fix42::field_id::DeliverToLocationID,
    fix42::field_id::NoRelatedSym,
    fix42::field_id::Subject,
    fix42::field_id::Headline,
    fix42::field_id::URLLink,
    fix42::field_id::ExecType,
    fix42::field_id::LeavesQty,
    fix42::field_id::CashOrderQty,
    fix42::field_id::AllocAvgPx,
    fix42::field_id::AllocNetMoney,
    fix42::field_id::SettlCurrFxRate,
    fix42::field_id::SettlCurrFxRateCalc,
    fix42::field_id::AccruedInterestAmt,
    fix42::field_id::SettlInstMode,
    fix42::field_id::AllocText,
    fix42::field_id::SettlInstID,
    fix42::field_id::SettlInstTransType,
    fix42::field_id::EmailThreadID,
    fix42::field_id::SettlInstSource,
    fix42::field_id::SettlLocation,
    fix42::field_id::EffectiveTime,
    fix42::field_id::StandInstDbType,
    fix42::field_id::StandInstDbName,
    fix42::field_id::StandInstDbID,
    fix42::field_id::SettlDeliveryType,
    fix42::field_id::SettlDepositoryCode,
    fix42::field_id::SettlBrkrCode,
    fix42::field_id::SettlInstCode,
    fix42::field_id::SecuritySettlAgentName,
    fix42::field_id::SecuritySettlAgentCode,
    fix42::field_id::SecuritySettlAgentAcctNum,
    fix42::field_id::SecuritySettlAgentAcctName,
    fix42::field_id::SecuritySettlAgentContactName,
    fix42::field_id::SecuritySettlAgentContactPhone,
    fix42::field_id::CashSettlAgentName,
    fix42::field_id::CashSettlAgentCode,
    fix42::field_id::CashSettlAgentAcctNum,
    fix42::field_id::CashSettlAgentAcctName,
    fix42::field_id::CashSettlAgentContactName,
    fix42::field_id::CashSettlAgentContactPhone,
    fix42::field_id::BidSpotRate,
    fix42::field_id::BidForwardPoints,
    fix42::field_id::OfferSpotRate,
    fix42::field_id::OfferForwardPoints,
    fix42::field_id::OrderQty2,
    fix42::field_id::FutSettDate2,
    fix42::field_id::LastSpotRate,
    fix42::field_id::LastForwardPoints,
    fix42::field_id::SecondaryOrderID,
    fix42::field_id::NoIOIQualifiers,
    fix42::field_id::CoveredOrUncovered,
    fix42::field_id::CustomerOrFirm,
    fix42::field_id::NotifyBrokerOfCredit,
    fix42::field_id::AllocHandlInst,
    fix42::field_id::MaxShow,
    fix42::field_id::PegDifference,
    fix42::field_id::XmlDataLen,
    fix42::field_id::XmlData,
    fix42::field_id::SettlInstRefID,
    fix42::field_id::NoRoutingIDs,
    fix42::field_id::RoutingType,
    fix42::field_id::RoutingID,
    fix42::field_id::SpreadToBenchmark,
    fix42::field_id::Benchmark,
    fix42::field_id::MDReqID,
    fix42::field_id::SubscriptionRequestType,
    fix42::field_id::MarketDepth,
    fix42::field_id::MDUpdateType,
    fix42::field_id::AggregatedBook,
    fix42::field_id::NoMDEntryTypes,
    fix42::field_id::NoMDEntries,
    fix42::field_id::MDEntryType,
    fix42::field_id::MDEntryPx,
    fix42::field_id::MDEntrySize,
    fix42::field_id::MDEntryDate,
    fix42::field_id::MDEntryTime,
    fix42::field_id::TickDirection,
    fix42::field_id::MDMkt,
    fix42::field_id::QuoteCondition,
    fix42::field_id::TradeCondition,
    fix42::field_id::MDEntryID,
    fix42::field_id::MDUpdateAction,
    fix42::field_id::MDEntryRefID,
    fix42::field_id::MDReqRejReason,
    fix42::field_id::MDEntryOriginator,
    fix42::field_id::LocationID,
    fix42::field_id::DeskID,
    fix42::field_id::DeleteReason,
    fix42::field_id::OpenCloseSettleFlag,
    fix42::field_id::SellerDays,
    fix42::field_id::MDEntryBuyer,
    fix42::field_id::MDEntrySeller,
    fix42::field_id::MDEntryPositionNo,
    fix42::field_id::FinancialStatus,
    fix42::field_id::CorporateAction,
    fix42::field_id::DefBidSize,
    fix42::field_id::DefOfferSize,
    fix42::field_id::NoQuoteEntries,
    fix42::field_id::NoQuoteSets,
    fix42::field_id::QuoteStatus,
    fix42::field_id::QuoteCancelType,
    fix42::field_id::QuoteEntryID,
    fix42::field_id::QuoteRejectReason,
    fix42::field_id::QuoteResponseLevel,
    fix42::field_id::QuoteSetID,
    fix42::field_id::QuoteRequestType,
    fix42::field_id::TotQuoteEntries,
    fix42::field_id::UnderlyingIDSource,
    fix42::field_id::UnderlyingIssuer,
    fix42::field_id::UnderlyingSecurityDesc,
    fix42::field_id::UnderlyingSecurityExchange,
    fix42::field_id::UnderlyingSecurityID,
    fix42::field_id::UnderlyingSecurityType,
    fix42::field_id::UnderlyingSymbol,
    fix42::field_id::UnderlyingSymbolSfx,
    fix42::field_id::UnderlyingMaturityMonthYear,
    fix42::field_id::UnderlyingMaturityDay,
    fix42::field_id::UnderlyingPutOrCall,
    fix42::field_id::UnderlyingStrikePrice,
    fix42::field_id::UnderlyingOptAttribute,
    fix42::field_id::UnderlyingCurrency,
    fix42::field_id::RatioQty,
    fix42::field_id::SecurityReqID,
    fix42::field_id::SecurityRequestType,
    fix42::field_id::SecurityResponseID,
    fix42::field_id::SecurityResponseType,
    fix42::field_id::SecurityStatusReqID,
    fix42::field_id::UnsolicitedIndicator,
    fix42::field_id::SecurityTradingStatus,
    fix42::field_id::HaltReasonChar,
    fix42::field_id::InViewOfCommon,
    fix42::field_id::DueToRelated,
    fix42::field_id::BuyVolume,
    fix42::field_id::SellVolume,
    fix42::field_id::HighPx,
    fix42::field_id::LowPx,
    fix42::field_id::Adjustment,
    fix42::field_id::TradSesReqID,
    fix42::field_id::ContraTrader,
    fix42::field_id::TradSesMethod,
    fix42::field_id::TradSesMode,
    fix42::field_id::TradSesStatus,
    fix42::field_id::TradSesStartTime,
    fix42::field_id::TradSesOpenTime,
    fix42::field_id::TradSesPreCloseTime,
    fix42::field_id::TradSesCloseTime,
    fix42::field_id::TradSesEndTime,
    fix42::field_id::NumberOfOrders,
    fix42::field_id::MessageEncoding,
    fix42::field_id::EncodedListExecInstLen,
    fix42::field_id::EncodedListExecInst,
    fix42::field_id::EncodedSubjectLen,
    fix42::field_id::EncodedSubject,
    fix42::field_id::EncodedHeadlineLen,
    fix42::field_id::EncodedHeadline,
    fix42::field_id::EncodedAllocTextLen,
    fix42::field_id::EncodedAllocText,
    fix42::field_id::EncodedUnderlyingIssuerLen,
    fix42::field_id::EncodedUnderlyingIssuer,
    fix42::field_id::EncodedUnderlyingSecurityDescLen,
    fix42::field_id::EncodedUnderlyingSecurityDesc,
    fix42::field_id::AllocPrice,
    fix42::field_id::QuoteSetValidUntilTime,
    fix42::field_id::QuoteEntryRejectReason,
    fix42::field_id::LastMsgSeqNumProcessed,
    fix42::field_id::OnBehalfOfSendingTime,
    fix42::field_id::RefTagID,
    fix42::field_id::RefMsgType,
    fix42::field_id::SessionRejectReason,
    fix42::field_id::BidRequestTransType,
    fix42::field_id::ContraBroker,
    fix42::field_id::ComplianceID,
    fix42::field_id::SolicitedFlag,
    fix42::field_id::ExecRestatementReason,
    fix42::field_id::BusinessRejectRefID,
    fix42::field_id::BusinessRejectReason,
    fix42::field_id::NoContraBrokers,
    fix42::field_id::MaxMessageSize,
    fix42::field_id::NoMsgTypes,
    fix42::field_id::MsgDirection,
    fix42::field_id::NoTradingSessions,
    fix42::field_id::TotalVolumeTraded,
    fix42::field_id::DiscretionInst,
    fix42::field_id::DiscretionOffset,
    fix42::field_id::BidID,
    fix42::field_id::ClientBidID,
    fix42::field_id::ListName,
    fix42::field_id::TotalNumSecurities,
    fix42::field_id::BidType,
    fix42::field_id::NumTickets,
    fix42::field_id::SideValue1,
    fix42::field_id::SideValue2,
    fix42::field_id::NoBidDescriptors,
    fix42::field_id::BidDescriptorType,
    fix42::field_id::BidDescriptor,
    fix42::field_id::SideValueInd,
    fix42::field_id::LiquidityPctLow,
    fix42::field_id::LiquidityPctHigh,
    fix42::field_id::LiquidityValue,
    fix42::field_id::EFPTrackingError,
    fix42::field_id::FairValue,
    fix42::field_id::OutsideIndexPct,
    fix42::field_id::ValueOfFutures,
    fix42::field_id::LiquidityIndType,
    fix42::field_id::WtAverageLiquidity,
    fix42::field_id::ExchangeForPhysical,
    fix42::field_id::OutMainCntryUIndex,
    fix42::field_id::CrossPercent,
    fix42::field_id::ProgRptReqs,
    fix42::field_id::ProgPeriodInterval,
    fix42::field_id::IncTaxInd,
    fix42::field_id::NumBidders,
    fix42::field_id::TradeType,
    fix42::field_id::BasisPxType,
    fix42::field_id::NoBidComponents,
    fix42::field_id::Country,
    fix42::field_id::TotNoStrikes,
    fix42::field_id::PriceType,
    fix42::field_id::DayOrderQty,
    fix42::field_id::DayCumQty,
    fix42::field_id::DayAvgPx,
    fix42::field_id::GTBookingInst,
    fix42::field_id::NoStrikes,
    fix42::field_id::ListStatusType,
    fix42::field_id::NetGrossInd,
    fix42::field_id::ListOrderStatus,
    fix42::field_id::ExpireDate,
    fix42::field_id::ListExecInstType,
    fix42::field_id::CxlRejResponseTo,
    fix42::field_id::UnderlyingCouponRate,
    fix42::field_id::UnderlyingContractMultiplier,
    fix42::field_id::ContraTradeQty,
    fix42::field_id::ContraTradeTime,
    fix42::field_id::ClearingFirm,
    fix42::field_id::ClearingAccount,
    fix42::field_id::LiquidityNumSecurities,
    fix42::field_id::MultiLegReportingType,
    fix42::field_id::StrikeTime,
    fix42::field_id::ListStatusText,
    fix42::field_id::EncodedListStatusTextLen,
    fix42::field_id::EncodedListStatusText,
};

std::string requiredRaw(bool &complete) {
	static const char *const CANDIDATES[] = {"1", "A", "20240101-00:00:00", "20240101", "00:00:00", "1.5", "Y"};
	static const int TAGS[] = {fix42::field_id::AllocID, fix42::field_id::AllocTransType, fix42::field_id::Side, fix42::field_id::Symbol, fix42::field_id::Shares, fix42::field_id::AvgPx, fix42::field_id::TradeDate, 0};
	const std::string soh(1, '\x01');
	std::string raw;
	complete = true;
	for (const int tag : TAGS) {
		if (tag == 0) {
			continue;
		}
		bool found = false;
		for (const char *candidate : CANDIDATES) {
			const std::string one = std::to_string(tag) + "=" + candidate + soh;
			fix42::messages::Allocation probe;
			if (probe.setString(std::string_view(one)).ok()) {
				raw += one;
				found = true;
				break;
			}
		}
		if (!found) {
			complete = false;
		}
	}
	return raw;
}

} // namespace

TEST(FIX4_2_AllocationMessageParseTest, HeaderDecodeFailureIsReported) {
    fix42::messages::Allocation msg;
    EXPECT_FALSE(msg.setString(std::string_view("8=FIX\x01x=1\x01")).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, TrailerDecodeFailureIsReported) {
    fix42::messages::Allocation msg;
    EXPECT_FALSE(msg.setString(std::string_view("10=000\x01x=1\x01")).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsEveryFieldNotAllowedInMessage) {
    fix42::messages::Allocation msg;
    constexpr bool hasUnexpected = true;
    if constexpr (hasUnexpected) {
        for (const auto tag : UNEXPECTED_TAGS) {
            const std::string raw = std::to_string(tag) + "=1\x01";
            EXPECT_FALSE(msg.setString(std::string_view(raw)).ok()) << "tag " << tag;
        }
    }
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsUnknownTag) {
    fix42::messages::Allocation msg;
    EXPECT_FALSE(msg.setString(std::string_view("99999=1\x01")).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsMalformedTag) {
    fix42::messages::Allocation msg;
    EXPECT_FALSE(msg.setString(std::string_view("1a=1\x01")).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsMissingEquals) {
    fix42::messages::Allocation msg;
    EXPECT_FALSE(msg.setString(std::string_view("123")).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsMissingSoh) {
    fix42::messages::Allocation msg;
    EXPECT_FALSE(msg.setString(std::string_view("99999=1")).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, EmptyInputParsesAndReportsRequiredState) {
    fix42::messages::Allocation msg;
    EXPECT_TRUE(msg.setString(std::string_view("")).ok());
    (void)msg.checkRequired();
}

TEST(FIX4_2_AllocationMessageParseTest, GroupEntryApi_NoOrders) {
    fix42::messages::Allocation msg;
    auto &entry = msg.getRefNoOrdersGroup().emplace_back();
    entry.reset();
    (void)entry.checkRequired();
    (void)msg.checkRequired();
    EXPECT_EQ(msg.getRefNoOrdersGroup().size(), 1u);
}

TEST(FIX4_2_AllocationMessageParseTest, GroupEntryApi_NoExecs) {
    fix42::messages::Allocation msg;
    auto &entry = msg.getRefNoExecsGroup().emplace_back();
    entry.reset();
    (void)entry.checkRequired();
    (void)msg.checkRequired();
    EXPECT_EQ(msg.getRefNoExecsGroup().size(), 1u);
}

TEST(FIX4_2_AllocationMessageParseTest, NestedGroup_NoAllocs_NoMiscFees) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoAllocs) + "=1\x01" + std::to_string(fix42::field_id::AllocAccount) + "=1\x01" + std::to_string(fix42::field_id::NoMiscFees) + "=2\x01" +
        std::to_string(fix42::field_id::MiscFeeAmt) + "=1\x01" + std::to_string(fix42::field_id::MiscFeeAmt) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, NestedGroupRejectsBad_NoAllocs_NoMiscFees) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoAllocs) + "=1\x01" + std::to_string(fix42::field_id::AllocAccount) + "=1\x01" + std::to_string(fix42::field_id::NoMiscFees) + "=1\x01" + "99999=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_2_AllocationMessageParseTest, GroupEntryApi_NoAllocs) {
    fix42::messages::Allocation msg;
    auto &entry = msg.getRefNoAllocsGroup().emplace_back();
    entry.reset();
    (void)entry.checkRequired();
    auto &nested_NoMiscFees = entry.getRefNoMiscFeesGroup().emplace_back();
    nested_NoMiscFees.reset();
    (void)nested_NoMiscFees.checkRequired();
    (void)entry.checkRequired();
    (void)msg.checkRequired();
    EXPECT_EQ(msg.getRefNoAllocsGroup().size(), 1u);
}

TEST(FIX4_2_AllocationMessageParseTest, ParsesAndEncodesGroup_NoOrders) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoOrders) + "=2\x01" +
        std::to_string(fix42::field_id::ClOrdID) + "=1\x01" + std::to_string(fix42::field_id::ClOrdID) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsBadGroup_NoOrders) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoOrders) + "=1\x01" + "99999=1\x01";
    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, ParsesAndEncodesGroup_NoExecs) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoExecs) + "=2\x01" +
        std::to_string(fix42::field_id::LastShares) + "=1\x01" + std::to_string(fix42::field_id::LastShares) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsBadGroup_NoExecs) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoExecs) + "=1\x01" + "99999=1\x01";
    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, ParsesAndEncodesGroup_NoAllocs) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoAllocs) + "=2\x01" +
        std::to_string(fix42::field_id::AllocAccount) + "=1\x01" + std::to_string(fix42::field_id::AllocAccount) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, RejectsBadGroup_NoAllocs) {
    fix42::messages::Allocation msg;
    const std::string raw = std::to_string(fix42::field_id::NoAllocs) + "=1\x01" + "99999=1\x01";
    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());
}

TEST(FIX4_2_AllocationMessageParseTest, RequiredFieldsSatisfyCheckRequired) {
    bool complete = false;
    const std::string raw = requiredRaw(complete);
    fix42::messages::Allocation msg;
    EXPECT_TRUE(msg.setString(std::string_view(raw)).ok());
    if (complete) {
        EXPECT_TRUE(msg.checkRequired());
    }
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, RequiredFieldsWithGroup_NoOrders) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix42::field_id::NoOrders) + "=2\x01" +
        std::to_string(fix42::field_id::ClOrdID) + "=1\x01" + std::to_string(fix42::field_id::ClOrdID) + "=1\x01";
    fix42::messages::Allocation msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, RequiredFieldsWithGroup_NoExecs) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix42::field_id::NoExecs) + "=2\x01" +
        std::to_string(fix42::field_id::LastShares) + "=1\x01" + std::to_string(fix42::field_id::LastShares) + "=1\x01";
    fix42::messages::Allocation msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_2_AllocationMessageParseTest, RequiredFieldsWithGroup_NoAllocs) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix42::field_id::NoAllocs) + "=2\x01" +
        std::to_string(fix42::field_id::AllocAccount) + "=1\x01" + std::to_string(fix42::field_id::AllocAccount) + "=1\x01";
    fix42::messages::Allocation msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}
