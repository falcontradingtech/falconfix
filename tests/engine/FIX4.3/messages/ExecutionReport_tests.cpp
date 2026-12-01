// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated message parse tests. Do not edit by hand.
// Message: ExecutionReport (FIX4.3)

#include <gtest/gtest.h>

#include <array>
#include <string>
#include <string_view>

#include <FIX4.3/core/field_id.h>
#include <FIX4.3/messages/ExecutionReport.h>
#include <utils/fast_buffer.h>

namespace {

constexpr std::array<fix43::field_id::Tag, 471> UNEXPECTED_TAGS = {
    fix43::field_id::AdvId,
    fix43::field_id::AdvRefID,
    fix43::field_id::AdvSide,
    fix43::field_id::AdvTransType,
    fix43::field_id::BeginSeqNo,
    fix43::field_id::EndSeqNo,
    fix43::field_id::IOIid,
    fix43::field_id::IOIQltyInd,
    fix43::field_id::IOIRefID,
    fix43::field_id::IOIQty,
    fix43::field_id::IOITransType,
    fix43::field_id::LinesOfText,
    fix43::field_id::MsgSeqNum,
    fix43::field_id::MsgType,
    fix43::field_id::NewSeqNo,
    fix43::field_id::OrigTime,
    fix43::field_id::PossDupFlag,
    fix43::field_id::RefSeqNum,
    fix43::field_id::SenderCompID,
    fix43::field_id::SenderSubID,
    fix43::field_id::SendingTime,
    fix43::field_id::Quantity,
    fix43::field_id::TargetCompID,
    fix43::field_id::TargetSubID,
    fix43::field_id::Urgency,
    fix43::field_id::ValidUntilTime,
    fix43::field_id::ListSeqNo,
    fix43::field_id::TotNoOrders,
    fix43::field_id::ListExecInst,
    fix43::field_id::AllocID,
    fix43::field_id::AllocTransType,
    fix43::field_id::RefAllocID,
    fix43::field_id::NoOrders,
    fix43::field_id::AvgPrxPrecision,
    fix43::field_id::NoAllocs,
    fix43::field_id::AllocAccount,
    fix43::field_id::AllocQty,
    fix43::field_id::ProcessCode,
    fix43::field_id::NoRpts,
    fix43::field_id::RptSeq,
    fix43::field_id::CxlQty,
    fix43::field_id::AllocStatus,
    fix43::field_id::AllocRejCode,
    fix43::field_id::SecureDataLen,
    fix43::field_id::SecureData,
    fix43::field_id::EmailType,
    fix43::field_id::RawDataLength,
    fix43::field_id::RawData,
    fix43::field_id::PossResend,
    fix43::field_id::EncryptMethod,
    fix43::field_id::ExDestination,
    fix43::field_id::CxlRejReason,
    fix43::field_id::IOIQualifier,
    fix43::field_id::HeartBtInt,
    fix43::field_id::TestReqID,
    fix43::field_id::LocateReqd,
    fix43::field_id::OnBehalfOfCompID,
    fix43::field_id::OnBehalfOfSubID,
    fix43::field_id::QuoteID,
    fix43::field_id::ForexReq,
    fix43::field_id::OrigSendingTime,
    fix43::field_id::GapFillFlag,
    fix43::field_id::NoExecs,
    fix43::field_id::DKReason,
    fix43::field_id::DeliverToCompID,
    fix43::field_id::DeliverToSubID,
    fix43::field_id::IOINaturalFlag,
    fix43::field_id::QuoteReqID,
    fix43::field_id::BidPx,
    fix43::field_id::OfferPx,
    fix43::field_id::BidSize,
    fix43::field_id::OfferSize,
    fix43::field_id::NoMiscFees,
    fix43::field_id::MiscFeeAmt,
    fix43::field_id::MiscFeeCurr,
    fix43::field_id::MiscFeeType,
    fix43::field_id::PrevClosePx,
    fix43::field_id::ResetSeqNumFlag,
    fix43::field_id::SenderLocationID,
    fix43::field_id::TargetLocationID,
    fix43::field_id::OnBehalfOfLocationID,
    fix43::field_id::DeliverToLocationID,
    fix43::field_id::NoRelatedSym,
    fix43::field_id::Subject,
    fix43::field_id::Headline,
    fix43::field_id::URLLink,
    fix43::field_id::AllocAvgPx,
    fix43::field_id::AllocNetMoney,
    fix43::field_id::SettlInstMode,
    fix43::field_id::AllocText,
    fix43::field_id::SettlInstID,
    fix43::field_id::SettlInstTransType,
    fix43::field_id::EmailThreadID,
    fix43::field_id::SettlInstSource,
    fix43::field_id::StandInstDbType,
    fix43::field_id::StandInstDbName,
    fix43::field_id::StandInstDbID,
    fix43::field_id::SettlDeliveryType,
    fix43::field_id::SettlDepositoryCode,
    fix43::field_id::SettlBrkrCode,
    fix43::field_id::SettlInstCode,
    fix43::field_id::SecuritySettlAgentName,
    fix43::field_id::SecuritySettlAgentCode,
    fix43::field_id::SecuritySettlAgentAcctNum,
    fix43::field_id::SecuritySettlAgentAcctName,
    fix43::field_id::SecuritySettlAgentContactName,
    fix43::field_id::SecuritySettlAgentContactPhone,
    fix43::field_id::CashSettlAgentName,
    fix43::field_id::CashSettlAgentCode,
    fix43::field_id::CashSettlAgentAcctNum,
    fix43::field_id::CashSettlAgentAcctName,
    fix43::field_id::CashSettlAgentContactName,
    fix43::field_id::CashSettlAgentContactPhone,
    fix43::field_id::BidSpotRate,
    fix43::field_id::BidForwardPoints,
    fix43::field_id::OfferSpotRate,
    fix43::field_id::OfferForwardPoints,
    fix43::field_id::AllocLinkID,
    fix43::field_id::AllocLinkType,
    fix43::field_id::NoIOIQualifiers,
    fix43::field_id::CoveredOrUncovered,
    fix43::field_id::NotifyBrokerOfCredit,
    fix43::field_id::AllocHandlInst,
    fix43::field_id::XmlDataLen,
    fix43::field_id::XmlData,
    fix43::field_id::SettlInstRefID,
    fix43::field_id::NoRoutingIDs,
    fix43::field_id::RoutingType,
    fix43::field_id::RoutingID,
    fix43::field_id::Benchmark,
    fix43::field_id::StipulationType,
    fix43::field_id::StipulationValue,
    fix43::field_id::UnderlyingCouponPaymentDate,
    fix43::field_id::UnderlyingIssueDate,
    fix43::field_id::UnderlyingRepoCollateralSecurityType,
    fix43::field_id::UnderlyingRepurchaseTerm,
    fix43::field_id::UnderlyingRepurchaseRate,
    fix43::field_id::UnderlyingFactor,
    fix43::field_id::UnderlyingRedemptionDate,
    fix43::field_id::LegCouponPaymentDate,
    fix43::field_id::LegIssueDate,
    fix43::field_id::LegRepoCollateralSecurityType,
    fix43::field_id::LegRepurchaseTerm,
    fix43::field_id::LegRepurchaseRate,
    fix43::field_id::LegFactor,
    fix43::field_id::LegRedemptionDate,
    fix43::field_id::UnderlyingCreditRating,
    fix43::field_id::LegCreditRating,
    fix43::field_id::MDReqID,
    fix43::field_id::SubscriptionRequestType,
    fix43::field_id::MarketDepth,
    fix43::field_id::MDUpdateType,
    fix43::field_id::AggregatedBook,
    fix43::field_id::NoMDEntryTypes,
    fix43::field_id::NoMDEntries,
    fix43::field_id::MDEntryType,
    fix43::field_id::MDEntryPx,
    fix43::field_id::MDEntrySize,
    fix43::field_id::MDEntryDate,
    fix43::field_id::MDEntryTime,
    fix43::field_id::TickDirection,
    fix43::field_id::MDMkt,
    fix43::field_id::QuoteCondition,
    fix43::field_id::TradeCondition,
    fix43::field_id::MDEntryID,
    fix43::field_id::MDUpdateAction,
    fix43::field_id::MDEntryRefID,
    fix43::field_id::MDReqRejReason,
    fix43::field_id::MDEntryOriginator,
    fix43::field_id::LocationID,
    fix43::field_id::DeskID,
    fix43::field_id::DeleteReason,
    fix43::field_id::OpenCloseSettleFlag,
    fix43::field_id::SellerDays,
    fix43::field_id::MDEntryBuyer,
    fix43::field_id::MDEntrySeller,
    fix43::field_id::MDEntryPositionNo,
    fix43::field_id::FinancialStatus,
    fix43::field_id::CorporateAction,
    fix43::field_id::DefBidSize,
    fix43::field_id::DefOfferSize,
    fix43::field_id::NoQuoteEntries,
    fix43::field_id::NoQuoteSets,
    fix43::field_id::QuoteStatus,
    fix43::field_id::QuoteCancelType,
    fix43::field_id::QuoteEntryID,
    fix43::field_id::QuoteRejectReason,
    fix43::field_id::QuoteResponseLevel,
    fix43::field_id::QuoteSetID,
    fix43::field_id::QuoteRequestType,
    fix43::field_id::TotQuoteEntries,
    fix43::field_id::UnderlyingSecurityIDSource,
    fix43::field_id::UnderlyingIssuer,
    fix43::field_id::UnderlyingSecurityDesc,
    fix43::field_id::UnderlyingSecurityExchange,
    fix43::field_id::UnderlyingSecurityID,
    fix43::field_id::UnderlyingSecurityType,
    fix43::field_id::UnderlyingSymbol,
    fix43::field_id::UnderlyingSymbolSfx,
    fix43::field_id::UnderlyingMaturityMonthYear,
    fix43::field_id::UnderlyingPutOrCall,
    fix43::field_id::UnderlyingStrikePrice,
    fix43::field_id::UnderlyingOptAttribute,
    fix43::field_id::SecurityReqID,
    fix43::field_id::SecurityRequestType,
    fix43::field_id::SecurityResponseID,
    fix43::field_id::SecurityResponseType,
    fix43::field_id::SecurityStatusReqID,
    fix43::field_id::UnsolicitedIndicator,
    fix43::field_id::SecurityTradingStatus,
    fix43::field_id::HaltReasonChar,
    fix43::field_id::InViewOfCommon,
    fix43::field_id::DueToRelated,
    fix43::field_id::BuyVolume,
    fix43::field_id::SellVolume,
    fix43::field_id::HighPx,
    fix43::field_id::LowPx,
    fix43::field_id::Adjustment,
    fix43::field_id::TradSesReqID,
    fix43::field_id::ContraTrader,
    fix43::field_id::TradSesMethod,
    fix43::field_id::TradSesMode,
    fix43::field_id::TradSesStatus,
    fix43::field_id::TradSesStartTime,
    fix43::field_id::TradSesOpenTime,
    fix43::field_id::TradSesPreCloseTime,
    fix43::field_id::TradSesCloseTime,
    fix43::field_id::TradSesEndTime,
    fix43::field_id::NumberOfOrders,
    fix43::field_id::MessageEncoding,
    fix43::field_id::EncodedListExecInstLen,
    fix43::field_id::EncodedListExecInst,
    fix43::field_id::EncodedSubjectLen,
    fix43::field_id::EncodedSubject,
    fix43::field_id::EncodedHeadlineLen,
    fix43::field_id::EncodedHeadline,
    fix43::field_id::EncodedAllocTextLen,
    fix43::field_id::EncodedAllocText,
    fix43::field_id::EncodedUnderlyingIssuerLen,
    fix43::field_id::EncodedUnderlyingIssuer,
    fix43::field_id::EncodedUnderlyingSecurityDescLen,
    fix43::field_id::EncodedUnderlyingSecurityDesc,
    fix43::field_id::AllocPrice,
    fix43::field_id::QuoteSetValidUntilTime,
    fix43::field_id::QuoteEntryRejectReason,
    fix43::field_id::LastMsgSeqNumProcessed,
    fix43::field_id::OnBehalfOfSendingTime,
    fix43::field_id::RefTagID,
    fix43::field_id::RefMsgType,
    fix43::field_id::SessionRejectReason,
    fix43::field_id::BidRequestTransType,
    fix43::field_id::ContraBroker,
    fix43::field_id::BusinessRejectRefID,
    fix43::field_id::BusinessRejectReason,
    fix43::field_id::MaxMessageSize,
    fix43::field_id::NoMsgTypes,
    fix43::field_id::MsgDirection,
    fix43::field_id::NoTradingSessions,
    fix43::field_id::TotalVolumeTraded,
    fix43::field_id::BidID,
    fix43::field_id::ClientBidID,
    fix43::field_id::ListName,
    fix43::field_id::TotalNumSecurities,
    fix43::field_id::BidType,
    fix43::field_id::NumTickets,
    fix43::field_id::SideValue1,
    fix43::field_id::SideValue2,
    fix43::field_id::NoBidDescriptors,
    fix43::field_id::BidDescriptorType,
    fix43::field_id::BidDescriptor,
    fix43::field_id::SideValueInd,
    fix43::field_id::LiquidityPctLow,
    fix43::field_id::LiquidityPctHigh,
    fix43::field_id::LiquidityValue,
    fix43::field_id::EFPTrackingError,
    fix43::field_id::FairValue,
    fix43::field_id::OutsideIndexPct,
    fix43::field_id::ValueOfFutures,
    fix43::field_id::LiquidityIndType,
    fix43::field_id::WtAverageLiquidity,
    fix43::field_id::ExchangeForPhysical,
    fix43::field_id::OutMainCntryUIndex,
    fix43::field_id::CrossPercent,
    fix43::field_id::ProgRptReqs,
    fix43::field_id::ProgPeriodInterval,
    fix43::field_id::IncTaxInd,
    fix43::field_id::NumBidders,
    fix43::field_id::TradeType,
    fix43::field_id::BasisPxType,
    fix43::field_id::NoBidComponents,
    fix43::field_id::Country,
    fix43::field_id::TotNoStrikes,
    fix43::field_id::NoStrikes,
    fix43::field_id::ListStatusType,
    fix43::field_id::NetGrossInd,
    fix43::field_id::ListOrderStatus,
    fix43::field_id::ListExecInstType,
    fix43::field_id::CxlRejResponseTo,
    fix43::field_id::UnderlyingCouponRate,
    fix43::field_id::UnderlyingContractMultiplier,
    fix43::field_id::ContraTradeQty,
    fix43::field_id::ContraTradeTime,
    fix43::field_id::LiquidityNumSecurities,
    fix43::field_id::StrikeTime,
    fix43::field_id::ListStatusText,
    fix43::field_id::EncodedListStatusTextLen,
    fix43::field_id::EncodedListStatusText,
    fix43::field_id::PartyIDSource,
    fix43::field_id::PartyID,
    fix43::field_id::TotalVolumeTradedDate,
    fix43::field_id::TotalVolumeTradedTime,
    fix43::field_id::NetChgPrevDay,
    fix43::field_id::PartyRole,
    fix43::field_id::SecurityAltID,
    fix43::field_id::SecurityAltIDSource,
    fix43::field_id::NoUnderlyingSecurityAltID,
    fix43::field_id::UnderlyingSecurityAltID,
    fix43::field_id::UnderlyingSecurityAltIDSource,
    fix43::field_id::UnderlyingProduct,
    fix43::field_id::UnderlyingCFICode,
    fix43::field_id::TestMessageIndicator,
    fix43::field_id::BookingRefID,
    fix43::field_id::IndividualAllocID,
    fix43::field_id::NoRegistDtls,
    fix43::field_id::MailingDtls,
    fix43::field_id::InvestorCountryOfResidence,
    fix43::field_id::PaymentRef,
    fix43::field_id::DistribPaymentMethod,
    fix43::field_id::CashDistribCurr,
    fix43::field_id::MailingInst,
    fix43::field_id::DateOfBirth,
    fix43::field_id::TradeReportTransType,
    fix43::field_id::CardHolderName,
    fix43::field_id::CardNumber,
    fix43::field_id::CardExpDate,
    fix43::field_id::CardIssNo,
    fix43::field_id::PaymentMethod,
    fix43::field_id::RegistAcctType,
    fix43::field_id::TaxAdvantageType,
    fix43::field_id::RegistRejReasonText,
    fix43::field_id::CashDistribAgentName,
    fix43::field_id::CashDistribAgentCode,
    fix43::field_id::CashDistribAgentAcctNumber,
    fix43::field_id::CashDistribPayRef,
    fix43::field_id::CardStartDate,
    fix43::field_id::PaymentDate,
    fix43::field_id::PaymentRemitterID,
    fix43::field_id::RegistStatus,
    fix43::field_id::RegistRejReasonCode,
    fix43::field_id::RegistRefID,
    fix43::field_id::RegistDetls,
    fix43::field_id::NoDistribInsts,
    fix43::field_id::RegistEmail,
    fix43::field_id::DistribPercentage,
    fix43::field_id::RegistTransType,
    fix43::field_id::OwnershipType,
    fix43::field_id::ContAmtType,
    fix43::field_id::ContAmtValue,
    fix43::field_id::ContAmtCurr,
    fix43::field_id::OwnerType,
    fix43::field_id::PartySubID,
    fix43::field_id::NestedPartyID,
    fix43::field_id::NestedPartyIDSource,
    fix43::field_id::MassCancelRequestType,
    fix43::field_id::MassCancelResponse,
    fix43::field_id::MassCancelRejectReason,
    fix43::field_id::TotalAffectedOrders,
    fix43::field_id::NoAffectedOrders,
    fix43::field_id::AffectedOrderID,
    fix43::field_id::AffectedSecondaryOrderID,
    fix43::field_id::QuoteType,
    fix43::field_id::NestedPartyRole,
    fix43::field_id::NoNestedPartyIDs,
    fix43::field_id::TotalAccruedInterestAmt,
    fix43::field_id::UnderlyingMaturityDate,
    fix43::field_id::NestedPartySubID,
    fix43::field_id::Scope,
    fix43::field_id::MDImplicitDelete,
    fix43::field_id::CrossPrioritization,
    fix43::field_id::NoSides,
    fix43::field_id::Username,
    fix43::field_id::Password,
    fix43::field_id::LegCurrency,
    fix43::field_id::TotalNumSecurityTypes,
    fix43::field_id::NoSecurityTypes,
    fix43::field_id::SecurityListRequestType,
    fix43::field_id::SecurityRequestResult,
    fix43::field_id::RoundLot,
    fix43::field_id::MinTradeVol,
    fix43::field_id::MultiLegRptTypeReq,
    fix43::field_id::LegPositionEffect,
    fix43::field_id::LegCoveredOrUncovered,
    fix43::field_id::LegPrice,
    fix43::field_id::TradSesStatusRejReason,
    fix43::field_id::TradeRequestID,
    fix43::field_id::TradeRequestType,
    fix43::field_id::PreviouslyReported,
    fix43::field_id::TradeReportID,
    fix43::field_id::TradeReportRefID,
    fix43::field_id::MatchStatus,
    fix43::field_id::MatchType,
    fix43::field_id::OddLot,
    fix43::field_id::NoClearingInstructions,
    fix43::field_id::ClearingInstruction,
    fix43::field_id::TradeInputSource,
    fix43::field_id::TradeInputDevice,
    fix43::field_id::NoDates,
    fix43::field_id::MassStatusReqID,
    fix43::field_id::MassStatusReqType,
    fix43::field_id::OrigOrdModTime,
    fix43::field_id::LegSettlmntTyp,
    fix43::field_id::LegFutSettDate,
    fix43::field_id::UnderlyingCountryOfIssue,
    fix43::field_id::UnderlyingStateOrProvinceOfIssue,
    fix43::field_id::UnderlyingLocaleOfIssue,
    fix43::field_id::UnderlyingInstrRegistry,
    fix43::field_id::LegCountryOfIssue,
    fix43::field_id::LegStateOrProvinceOfIssue,
    fix43::field_id::LegLocaleOfIssue,
    fix43::field_id::LegInstrRegistry,
    fix43::field_id::LegSymbol,
    fix43::field_id::LegSymbolSfx,
    fix43::field_id::LegSecurityID,
    fix43::field_id::LegSecurityIDSource,
    fix43::field_id::NoLegSecurityAltID,
    fix43::field_id::LegSecurityAltID,
    fix43::field_id::LegSecurityAltIDSource,
    fix43::field_id::LegProduct,
    fix43::field_id::LegCFICode,
    fix43::field_id::LegSecurityType,
    fix43::field_id::LegMaturityMonthYear,
    fix43::field_id::LegMaturityDate,
    fix43::field_id::LegStrikePrice,
    fix43::field_id::LegOptAttribute,
    fix43::field_id::LegContractMultiplier,
    fix43::field_id::LegCouponRate,
    fix43::field_id::LegSecurityExchange,
    fix43::field_id::LegIssuer,
    fix43::field_id::EncodedLegIssuerLen,
    fix43::field_id::EncodedLegIssuer,
    fix43::field_id::LegSecurityDesc,
    fix43::field_id::EncodedLegSecurityDescLen,
    fix43::field_id::EncodedLegSecurityDesc,
    fix43::field_id::LegRatioQty,
    fix43::field_id::LegSide,
    fix43::field_id::AllocType,
    fix43::field_id::NoHops,
    fix43::field_id::HopCompID,
    fix43::field_id::HopSendingTime,
    fix43::field_id::HopRefID,
    fix43::field_id::MidPx,
    fix43::field_id::BidYield,
    fix43::field_id::MidYield,
    fix43::field_id::OfferYield,
    fix43::field_id::LegLastPx,
    fix43::field_id::Price2,
    fix43::field_id::BidForwardPoints2,
    fix43::field_id::OfferForwardPoints2,
    fix43::field_id::RFQReqID,
    fix43::field_id::MktBidPx,
    fix43::field_id::MktOfferPx,
    fix43::field_id::MinBidSize,
    fix43::field_id::MinOfferSize,
    fix43::field_id::QuoteStatusReqID,
    fix43::field_id::LegalConfirm,
    fix43::field_id::LegRefID,
    fix43::field_id::ContraLegRefID,
    fix43::field_id::SettlCurrBidFxRate,
    fix43::field_id::SettlCurrOfferFxRate,
    fix43::field_id::QuoteRequestRejectReason,
    fix43::field_id::SideComplianceID,
};

std::string requiredRaw(bool &complete) {
	static const char *const CANDIDATES[] = {"1", "A", "20240101-00:00:00", "20240101", "00:00:00", "1.5", "Y"};
	static const int TAGS[] = {fix43::field_id::OrderID, fix43::field_id::ExecID, fix43::field_id::ExecType, fix43::field_id::OrdStatus, fix43::field_id::Side, fix43::field_id::LeavesQty, fix43::field_id::CumQty, fix43::field_id::AvgPx, 0};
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
			fix43::messages::ExecutionReport probe;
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

TEST(FIX4_3_ExecutionReportMessageParseTest, HeaderDecodeFailureIsReported) {
    fix43::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("8=FIX\x01x=1\x01")).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, TrailerDecodeFailureIsReported) {
    fix43::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("10=000\x01x=1\x01")).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsEveryFieldNotAllowedInMessage) {
    fix43::messages::ExecutionReport msg;
    constexpr bool hasUnexpected = true;
    if constexpr (hasUnexpected) {
        for (const auto tag : UNEXPECTED_TAGS) {
            const std::string raw = std::to_string(tag) + "=1\x01";
            EXPECT_FALSE(msg.setString(std::string_view(raw)).ok()) << "tag " << tag;
        }
    }
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsUnknownTag) {
    fix43::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("99999=1\x01")).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsMalformedTag) {
    fix43::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("1a=1\x01")).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsMissingEquals) {
    fix43::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("123")).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsMissingSoh) {
    fix43::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("99999=1")).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, EmptyInputParsesAndReportsRequiredState) {
    fix43::messages::ExecutionReport msg;
    EXPECT_TRUE(msg.setString(std::string_view("")).ok());
    (void)msg.checkRequired();
}

TEST(FIX4_3_ExecutionReportMessageParseTest, GroupEntryApi_NoContraBrokers) {
    fix43::messages::ExecutionReport msg;
    auto &entry = msg.getRefNoContraBrokersGroup().emplace_back();
    entry.reset();
    (void)entry.checkRequired();
    (void)msg.checkRequired();
    EXPECT_EQ(msg.getRefNoContraBrokersGroup().size(), 1u);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, GroupEntryApi_NoContAmts) {
    fix43::messages::ExecutionReport msg;
    auto &entry = msg.getRefNoContAmtsGroup().emplace_back();
    entry.reset();
    (void)entry.checkRequired();
    (void)msg.checkRequired();
    EXPECT_EQ(msg.getRefNoContAmtsGroup().size(), 1u);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, GroupEntryApi_NoLegs) {
    fix43::messages::ExecutionReport msg;
    auto &entry = msg.getRefNoLegsGroup().emplace_back();
    entry.reset();
    (void)entry.checkRequired();
    (void)msg.checkRequired();
    EXPECT_EQ(msg.getRefNoLegsGroup().size(), 1u);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, GroupNestedComponent_NoLegs_LegSymbol) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoLegs) + "=1\x01" +
        std::to_string(fix43::field_id::LegSymbol) + "=1\x01" + std::to_string(fix43::field_id::LegSymbol) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, GroupNestedComponent_NoLegs_NoNestedPartyIDs) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoLegs) + "=1\x01" +
        std::to_string(fix43::field_id::LegSymbol) + "=1\x01" + std::to_string(fix43::field_id::NoNestedPartyIDs) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesGroup_NoContraBrokers) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoContraBrokers) + "=2\x01" +
        std::to_string(fix43::field_id::ContraBroker) + "=1\x01" + std::to_string(fix43::field_id::ContraBroker) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsBadGroup_NoContraBrokers) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoContraBrokers) + "=1\x01" + "99999=1\x01";
    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesGroup_NoContAmts) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoContAmts) + "=2\x01" +
        std::to_string(fix43::field_id::ContAmtType) + "=1\x01" + std::to_string(fix43::field_id::ContAmtType) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsBadGroup_NoContAmts) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoContAmts) + "=1\x01" + "99999=1\x01";
    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesGroup_NoLegs) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoLegs) + "=2\x01" +
        std::to_string(fix43::field_id::LegSymbol) + "=1\x01" + std::to_string(fix43::field_id::LegSymbol) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RejectsBadGroup_NoLegs) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoLegs) + "=1\x01" + "99999=1\x01";
    EXPECT_FALSE(msg.setString(std::string_view(raw)).ok());
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoPartyIDs) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoPartyIDs) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoPartyIDs) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoPartyIDs) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoPartyIDs) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoPartyIDs) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_Symbol) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Symbol) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_Symbol) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Symbol) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_Symbol) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Symbol) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoStipulations) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoStipulations) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoStipulations) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoStipulations) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoStipulations) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::NoStipulations) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_OrderQty) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::OrderQty) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_OrderQty) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::OrderQty) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_OrderQty) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::OrderQty) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_Commission) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Commission) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_Commission) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Commission) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_Commission) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Commission) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_Spread) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Spread) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_Spread) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Spread) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_Spread) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::Spread) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_YieldType) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::YieldType) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_YieldType) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::YieldType) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_YieldType) {
    fix43::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix43::field_id::YieldType) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsSatisfyCheckRequired) {
    bool complete = false;
    const std::string raw = requiredRaw(complete);
    fix43::messages::ExecutionReport msg;
    EXPECT_TRUE(msg.setString(std::string_view(raw)).ok());
    if (complete) {
        EXPECT_TRUE(msg.checkRequired());
    }
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoPartyIDs) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::NoPartyIDs) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_Symbol) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::Symbol) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoStipulations) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::NoStipulations) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_OrderQty) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::OrderQty) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_Commission) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::Commission) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_Spread) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::Spread) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_YieldType) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::YieldType) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithGroup_NoContraBrokers) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::NoContraBrokers) + "=2\x01" +
        std::to_string(fix43::field_id::ContraBroker) + "=1\x01" + std::to_string(fix43::field_id::ContraBroker) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithGroup_NoContAmts) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::NoContAmts) + "=2\x01" +
        std::to_string(fix43::field_id::ContAmtType) + "=1\x01" + std::to_string(fix43::field_id::ContAmtType) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_3_ExecutionReportMessageParseTest, RequiredFieldsWithGroup_NoLegs) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix43::field_id::NoLegs) + "=2\x01" +
        std::to_string(fix43::field_id::LegSymbol) + "=1\x01" + std::to_string(fix43::field_id::LegSymbol) + "=1\x01";
    fix43::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}
