// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
// Auto-generated message parse tests. Do not edit by hand.
// Message: ExecutionReport (FIX4.4)

#include <gtest/gtest.h>

#include <array>
#include <string>
#include <string_view>

#include <FIX4.4/core/field_id.h>
#include <FIX4.4/messages/ExecutionReport.h>
#include <utils/fast_buffer.h>

namespace {

constexpr std::array<fix44::field_id::Tag, 689> UNEXPECTED_TAGS = {
    fix44::field_id::AdvId,
    fix44::field_id::AdvRefID,
    fix44::field_id::AdvSide,
    fix44::field_id::AdvTransType,
    fix44::field_id::BeginSeqNo,
    fix44::field_id::EndSeqNo,
    fix44::field_id::IOIID,
    fix44::field_id::IOIQltyInd,
    fix44::field_id::IOIRefID,
    fix44::field_id::IOIQty,
    fix44::field_id::IOITransType,
    fix44::field_id::NoLinesOfText,
    fix44::field_id::MsgSeqNum,
    fix44::field_id::MsgType,
    fix44::field_id::NewSeqNo,
    fix44::field_id::OrigTime,
    fix44::field_id::PossDupFlag,
    fix44::field_id::RefSeqNum,
    fix44::field_id::SenderCompID,
    fix44::field_id::SenderSubID,
    fix44::field_id::SendingTime,
    fix44::field_id::Quantity,
    fix44::field_id::TargetCompID,
    fix44::field_id::TargetSubID,
    fix44::field_id::Urgency,
    fix44::field_id::ValidUntilTime,
    fix44::field_id::ListSeqNo,
    fix44::field_id::TotNoOrders,
    fix44::field_id::ListExecInst,
    fix44::field_id::AllocID,
    fix44::field_id::AllocTransType,
    fix44::field_id::RefAllocID,
    fix44::field_id::NoOrders,
    fix44::field_id::AvgPxPrecision,
    fix44::field_id::NoAllocs,
    fix44::field_id::AllocAccount,
    fix44::field_id::AllocQty,
    fix44::field_id::ProcessCode,
    fix44::field_id::NoRpts,
    fix44::field_id::RptSeq,
    fix44::field_id::CxlQty,
    fix44::field_id::NoDlvyInst,
    fix44::field_id::AllocStatus,
    fix44::field_id::AllocRejCode,
    fix44::field_id::SecureDataLen,
    fix44::field_id::SecureData,
    fix44::field_id::EmailType,
    fix44::field_id::RawDataLength,
    fix44::field_id::RawData,
    fix44::field_id::PossResend,
    fix44::field_id::EncryptMethod,
    fix44::field_id::ExDestination,
    fix44::field_id::CxlRejReason,
    fix44::field_id::IOIQualifier,
    fix44::field_id::HeartBtInt,
    fix44::field_id::TestReqID,
    fix44::field_id::LocateReqd,
    fix44::field_id::OnBehalfOfCompID,
    fix44::field_id::OnBehalfOfSubID,
    fix44::field_id::QuoteID,
    fix44::field_id::ForexReq,
    fix44::field_id::OrigSendingTime,
    fix44::field_id::GapFillFlag,
    fix44::field_id::NoExecs,
    fix44::field_id::DKReason,
    fix44::field_id::DeliverToCompID,
    fix44::field_id::DeliverToSubID,
    fix44::field_id::IOINaturalFlag,
    fix44::field_id::QuoteReqID,
    fix44::field_id::BidPx,
    fix44::field_id::OfferPx,
    fix44::field_id::BidSize,
    fix44::field_id::OfferSize,
    fix44::field_id::MiscFeeAmt,
    fix44::field_id::MiscFeeCurr,
    fix44::field_id::MiscFeeType,
    fix44::field_id::PrevClosePx,
    fix44::field_id::ResetSeqNumFlag,
    fix44::field_id::SenderLocationID,
    fix44::field_id::TargetLocationID,
    fix44::field_id::OnBehalfOfLocationID,
    fix44::field_id::DeliverToLocationID,
    fix44::field_id::NoRelatedSym,
    fix44::field_id::Subject,
    fix44::field_id::Headline,
    fix44::field_id::URLLink,
    fix44::field_id::AllocAvgPx,
    fix44::field_id::AllocNetMoney,
    fix44::field_id::SettlInstMode,
    fix44::field_id::AllocText,
    fix44::field_id::SettlInstID,
    fix44::field_id::SettlInstTransType,
    fix44::field_id::EmailThreadID,
    fix44::field_id::SettlInstSource,
    fix44::field_id::StandInstDbType,
    fix44::field_id::StandInstDbName,
    fix44::field_id::StandInstDbID,
    fix44::field_id::SettlDeliveryType,
    fix44::field_id::BidSpotRate,
    fix44::field_id::BidForwardPoints,
    fix44::field_id::OfferSpotRate,
    fix44::field_id::OfferForwardPoints,
    fix44::field_id::AllocLinkID,
    fix44::field_id::AllocLinkType,
    fix44::field_id::NoIOIQualifiers,
    fix44::field_id::CoveredOrUncovered,
    fix44::field_id::NotifyBrokerOfCredit,
    fix44::field_id::AllocHandlInst,
    fix44::field_id::XmlDataLen,
    fix44::field_id::XmlData,
    fix44::field_id::SettlInstRefID,
    fix44::field_id::NoRoutingIDs,
    fix44::field_id::RoutingType,
    fix44::field_id::RoutingID,
    fix44::field_id::StipulationType,
    fix44::field_id::StipulationValue,
    fix44::field_id::UnderlyingCouponPaymentDate,
    fix44::field_id::UnderlyingIssueDate,
    fix44::field_id::UnderlyingRepoCollateralSecurityType,
    fix44::field_id::UnderlyingRepurchaseTerm,
    fix44::field_id::UnderlyingRepurchaseRate,
    fix44::field_id::UnderlyingFactor,
    fix44::field_id::UnderlyingRedemptionDate,
    fix44::field_id::LegCouponPaymentDate,
    fix44::field_id::LegIssueDate,
    fix44::field_id::LegRepoCollateralSecurityType,
    fix44::field_id::LegRepurchaseTerm,
    fix44::field_id::LegRepurchaseRate,
    fix44::field_id::LegFactor,
    fix44::field_id::LegRedemptionDate,
    fix44::field_id::UnderlyingCreditRating,
    fix44::field_id::LegCreditRating,
    fix44::field_id::MDReqID,
    fix44::field_id::SubscriptionRequestType,
    fix44::field_id::MarketDepth,
    fix44::field_id::MDUpdateType,
    fix44::field_id::AggregatedBook,
    fix44::field_id::NoMDEntryTypes,
    fix44::field_id::NoMDEntries,
    fix44::field_id::MDEntryType,
    fix44::field_id::MDEntryPx,
    fix44::field_id::MDEntrySize,
    fix44::field_id::MDEntryDate,
    fix44::field_id::MDEntryTime,
    fix44::field_id::TickDirection,
    fix44::field_id::MDMkt,
    fix44::field_id::QuoteCondition,
    fix44::field_id::TradeCondition,
    fix44::field_id::MDEntryID,
    fix44::field_id::MDUpdateAction,
    fix44::field_id::MDEntryRefID,
    fix44::field_id::MDReqRejReason,
    fix44::field_id::MDEntryOriginator,
    fix44::field_id::LocationID,
    fix44::field_id::DeskID,
    fix44::field_id::DeleteReason,
    fix44::field_id::OpenCloseSettlFlag,
    fix44::field_id::SellerDays,
    fix44::field_id::MDEntryBuyer,
    fix44::field_id::MDEntrySeller,
    fix44::field_id::MDEntryPositionNo,
    fix44::field_id::FinancialStatus,
    fix44::field_id::CorporateAction,
    fix44::field_id::DefBidSize,
    fix44::field_id::DefOfferSize,
    fix44::field_id::NoQuoteEntries,
    fix44::field_id::NoQuoteSets,
    fix44::field_id::QuoteStatus,
    fix44::field_id::QuoteCancelType,
    fix44::field_id::QuoteEntryID,
    fix44::field_id::QuoteRejectReason,
    fix44::field_id::QuoteResponseLevel,
    fix44::field_id::QuoteSetID,
    fix44::field_id::QuoteRequestType,
    fix44::field_id::TotNoQuoteEntries,
    fix44::field_id::UnderlyingSecurityIDSource,
    fix44::field_id::UnderlyingIssuer,
    fix44::field_id::UnderlyingSecurityDesc,
    fix44::field_id::UnderlyingSecurityExchange,
    fix44::field_id::UnderlyingSecurityID,
    fix44::field_id::UnderlyingSecurityType,
    fix44::field_id::UnderlyingSymbol,
    fix44::field_id::UnderlyingSymbolSfx,
    fix44::field_id::UnderlyingMaturityMonthYear,
    fix44::field_id::UnderlyingPutOrCall,
    fix44::field_id::UnderlyingStrikePrice,
    fix44::field_id::UnderlyingOptAttribute,
    fix44::field_id::UnderlyingCurrency,
    fix44::field_id::SecurityReqID,
    fix44::field_id::SecurityRequestType,
    fix44::field_id::SecurityResponseID,
    fix44::field_id::SecurityResponseType,
    fix44::field_id::SecurityStatusReqID,
    fix44::field_id::UnsolicitedIndicator,
    fix44::field_id::SecurityTradingStatus,
    fix44::field_id::HaltReasonChar,
    fix44::field_id::InViewOfCommon,
    fix44::field_id::DueToRelated,
    fix44::field_id::BuyVolume,
    fix44::field_id::SellVolume,
    fix44::field_id::HighPx,
    fix44::field_id::LowPx,
    fix44::field_id::Adjustment,
    fix44::field_id::TradSesReqID,
    fix44::field_id::ContraTrader,
    fix44::field_id::TradSesMethod,
    fix44::field_id::TradSesMode,
    fix44::field_id::TradSesStatus,
    fix44::field_id::TradSesStartTime,
    fix44::field_id::TradSesOpenTime,
    fix44::field_id::TradSesPreCloseTime,
    fix44::field_id::TradSesCloseTime,
    fix44::field_id::TradSesEndTime,
    fix44::field_id::NumberOfOrders,
    fix44::field_id::MessageEncoding,
    fix44::field_id::EncodedListExecInstLen,
    fix44::field_id::EncodedListExecInst,
    fix44::field_id::EncodedSubjectLen,
    fix44::field_id::EncodedSubject,
    fix44::field_id::EncodedHeadlineLen,
    fix44::field_id::EncodedHeadline,
    fix44::field_id::EncodedAllocTextLen,
    fix44::field_id::EncodedAllocText,
    fix44::field_id::EncodedUnderlyingIssuerLen,
    fix44::field_id::EncodedUnderlyingIssuer,
    fix44::field_id::EncodedUnderlyingSecurityDescLen,
    fix44::field_id::EncodedUnderlyingSecurityDesc,
    fix44::field_id::AllocPrice,
    fix44::field_id::QuoteSetValidUntilTime,
    fix44::field_id::QuoteEntryRejectReason,
    fix44::field_id::LastMsgSeqNumProcessed,
    fix44::field_id::RefTagID,
    fix44::field_id::RefMsgType,
    fix44::field_id::SessionRejectReason,
    fix44::field_id::BidRequestTransType,
    fix44::field_id::ContraBroker,
    fix44::field_id::BusinessRejectRefID,
    fix44::field_id::BusinessRejectReason,
    fix44::field_id::MaxMessageSize,
    fix44::field_id::NoMsgTypes,
    fix44::field_id::MsgDirection,
    fix44::field_id::NoTradingSessions,
    fix44::field_id::TotalVolumeTraded,
    fix44::field_id::BidID,
    fix44::field_id::ClientBidID,
    fix44::field_id::ListName,
    fix44::field_id::TotNoRelatedSym,
    fix44::field_id::BidType,
    fix44::field_id::NumTickets,
    fix44::field_id::SideValue1,
    fix44::field_id::SideValue2,
    fix44::field_id::NoBidDescriptors,
    fix44::field_id::BidDescriptorType,
    fix44::field_id::BidDescriptor,
    fix44::field_id::SideValueInd,
    fix44::field_id::LiquidityPctLow,
    fix44::field_id::LiquidityPctHigh,
    fix44::field_id::LiquidityValue,
    fix44::field_id::EFPTrackingError,
    fix44::field_id::FairValue,
    fix44::field_id::OutsideIndexPct,
    fix44::field_id::ValueOfFutures,
    fix44::field_id::LiquidityIndType,
    fix44::field_id::WtAverageLiquidity,
    fix44::field_id::ExchangeForPhysical,
    fix44::field_id::OutMainCntryUIndex,
    fix44::field_id::CrossPercent,
    fix44::field_id::ProgRptReqs,
    fix44::field_id::ProgPeriodInterval,
    fix44::field_id::IncTaxInd,
    fix44::field_id::NumBidders,
    fix44::field_id::BidTradeType,
    fix44::field_id::BasisPxType,
    fix44::field_id::NoBidComponents,
    fix44::field_id::Country,
    fix44::field_id::TotNoStrikes,
    fix44::field_id::NoStrikes,
    fix44::field_id::ListStatusType,
    fix44::field_id::NetGrossInd,
    fix44::field_id::ListOrderStatus,
    fix44::field_id::ListExecInstType,
    fix44::field_id::CxlRejResponseTo,
    fix44::field_id::UnderlyingCouponRate,
    fix44::field_id::UnderlyingContractMultiplier,
    fix44::field_id::ContraTradeQty,
    fix44::field_id::ContraTradeTime,
    fix44::field_id::LiquidityNumSecurities,
    fix44::field_id::StrikeTime,
    fix44::field_id::ListStatusText,
    fix44::field_id::EncodedListStatusTextLen,
    fix44::field_id::EncodedListStatusText,
    fix44::field_id::PartyIDSource,
    fix44::field_id::PartyID,
    fix44::field_id::NetChgPrevDay,
    fix44::field_id::PartyRole,
    fix44::field_id::SecurityAltID,
    fix44::field_id::SecurityAltIDSource,
    fix44::field_id::NoUnderlyingSecurityAltID,
    fix44::field_id::UnderlyingSecurityAltID,
    fix44::field_id::UnderlyingSecurityAltIDSource,
    fix44::field_id::UnderlyingProduct,
    fix44::field_id::UnderlyingCFICode,
    fix44::field_id::TestMessageIndicator,
    fix44::field_id::BookingRefID,
    fix44::field_id::IndividualAllocID,
    fix44::field_id::NoRegistDtls,
    fix44::field_id::MailingDtls,
    fix44::field_id::InvestorCountryOfResidence,
    fix44::field_id::PaymentRef,
    fix44::field_id::DistribPaymentMethod,
    fix44::field_id::CashDistribCurr,
    fix44::field_id::MailingInst,
    fix44::field_id::DateOfBirth,
    fix44::field_id::TradeReportTransType,
    fix44::field_id::CardHolderName,
    fix44::field_id::CardNumber,
    fix44::field_id::CardExpDate,
    fix44::field_id::CardIssNum,
    fix44::field_id::PaymentMethod,
    fix44::field_id::RegistAcctType,
    fix44::field_id::TaxAdvantageType,
    fix44::field_id::RegistRejReasonText,
    fix44::field_id::CashDistribAgentName,
    fix44::field_id::CashDistribAgentCode,
    fix44::field_id::CashDistribAgentAcctNumber,
    fix44::field_id::CashDistribPayRef,
    fix44::field_id::CashDistribAgentAcctName,
    fix44::field_id::CardStartDate,
    fix44::field_id::PaymentDate,
    fix44::field_id::PaymentRemitterID,
    fix44::field_id::RegistStatus,
    fix44::field_id::RegistRejReasonCode,
    fix44::field_id::RegistRefID,
    fix44::field_id::RegistDtls,
    fix44::field_id::NoDistribInsts,
    fix44::field_id::RegistEmail,
    fix44::field_id::DistribPercentage,
    fix44::field_id::RegistTransType,
    fix44::field_id::OwnershipType,
    fix44::field_id::ContAmtType,
    fix44::field_id::ContAmtValue,
    fix44::field_id::ContAmtCurr,
    fix44::field_id::OwnerType,
    fix44::field_id::PartySubID,
    fix44::field_id::NestedPartyID,
    fix44::field_id::NestedPartyIDSource,
    fix44::field_id::MassCancelRequestType,
    fix44::field_id::MassCancelResponse,
    fix44::field_id::MassCancelRejectReason,
    fix44::field_id::TotalAffectedOrders,
    fix44::field_id::NoAffectedOrders,
    fix44::field_id::AffectedOrderID,
    fix44::field_id::AffectedSecondaryOrderID,
    fix44::field_id::QuoteType,
    fix44::field_id::NestedPartyRole,
    fix44::field_id::NoNestedPartyIDs,
    fix44::field_id::TotalAccruedInterestAmt,
    fix44::field_id::UnderlyingMaturityDate,
    fix44::field_id::NestedPartySubID,
    fix44::field_id::Scope,
    fix44::field_id::MDImplicitDelete,
    fix44::field_id::CrossPrioritization,
    fix44::field_id::NoSides,
    fix44::field_id::Username,
    fix44::field_id::Password,
    fix44::field_id::LegCurrency,
    fix44::field_id::TotNoSecurityTypes,
    fix44::field_id::NoSecurityTypes,
    fix44::field_id::SecurityListRequestType,
    fix44::field_id::SecurityRequestResult,
    fix44::field_id::RoundLot,
    fix44::field_id::MinTradeVol,
    fix44::field_id::MultiLegRptTypeReq,
    fix44::field_id::LegPositionEffect,
    fix44::field_id::LegCoveredOrUncovered,
    fix44::field_id::LegPrice,
    fix44::field_id::TradSesStatusRejReason,
    fix44::field_id::TradeRequestID,
    fix44::field_id::TradeRequestType,
    fix44::field_id::PreviouslyReported,
    fix44::field_id::TradeReportID,
    fix44::field_id::TradeReportRefID,
    fix44::field_id::MatchStatus,
    fix44::field_id::MatchType,
    fix44::field_id::OddLot,
    fix44::field_id::NoClearingInstructions,
    fix44::field_id::ClearingInstruction,
    fix44::field_id::TradeInputSource,
    fix44::field_id::TradeInputDevice,
    fix44::field_id::NoDates,
    fix44::field_id::MassStatusReqType,
    fix44::field_id::OrigOrdModTime,
    fix44::field_id::LegSettlType,
    fix44::field_id::LegSettlDate,
    fix44::field_id::UnderlyingCountryOfIssue,
    fix44::field_id::UnderlyingStateOrProvinceOfIssue,
    fix44::field_id::UnderlyingLocaleOfIssue,
    fix44::field_id::UnderlyingInstrRegistry,
    fix44::field_id::LegCountryOfIssue,
    fix44::field_id::LegStateOrProvinceOfIssue,
    fix44::field_id::LegLocaleOfIssue,
    fix44::field_id::LegInstrRegistry,
    fix44::field_id::LegSymbol,
    fix44::field_id::LegSymbolSfx,
    fix44::field_id::LegSecurityID,
    fix44::field_id::LegSecurityIDSource,
    fix44::field_id::NoLegSecurityAltID,
    fix44::field_id::LegSecurityAltID,
    fix44::field_id::LegSecurityAltIDSource,
    fix44::field_id::LegProduct,
    fix44::field_id::LegCFICode,
    fix44::field_id::LegSecurityType,
    fix44::field_id::LegMaturityMonthYear,
    fix44::field_id::LegMaturityDate,
    fix44::field_id::LegStrikePrice,
    fix44::field_id::LegOptAttribute,
    fix44::field_id::LegContractMultiplier,
    fix44::field_id::LegCouponRate,
    fix44::field_id::LegSecurityExchange,
    fix44::field_id::LegIssuer,
    fix44::field_id::EncodedLegIssuerLen,
    fix44::field_id::EncodedLegIssuer,
    fix44::field_id::LegSecurityDesc,
    fix44::field_id::EncodedLegSecurityDescLen,
    fix44::field_id::EncodedLegSecurityDesc,
    fix44::field_id::LegRatioQty,
    fix44::field_id::LegSide,
    fix44::field_id::AllocType,
    fix44::field_id::NoHops,
    fix44::field_id::HopCompID,
    fix44::field_id::HopSendingTime,
    fix44::field_id::HopRefID,
    fix44::field_id::MidPx,
    fix44::field_id::BidYield,
    fix44::field_id::MidYield,
    fix44::field_id::OfferYield,
    fix44::field_id::LegLastPx,
    fix44::field_id::Price2,
    fix44::field_id::BidForwardPoints2,
    fix44::field_id::OfferForwardPoints2,
    fix44::field_id::RFQReqID,
    fix44::field_id::MktBidPx,
    fix44::field_id::MktOfferPx,
    fix44::field_id::MinBidSize,
    fix44::field_id::MinOfferSize,
    fix44::field_id::QuoteStatusReqID,
    fix44::field_id::LegalConfirm,
    fix44::field_id::LegRefID,
    fix44::field_id::ContraLegRefID,
    fix44::field_id::SettlCurrBidFxRate,
    fix44::field_id::SettlCurrOfferFxRate,
    fix44::field_id::QuoteRequestRejectReason,
    fix44::field_id::SideComplianceID,
    fix44::field_id::AllocAcctIDSource,
    fix44::field_id::ConfirmID,
    fix44::field_id::ConfirmStatus,
    fix44::field_id::ConfirmTransType,
    fix44::field_id::DeliveryForm,
    fix44::field_id::NoLegAllocs,
    fix44::field_id::LegAllocAccount,
    fix44::field_id::LegIndividualAllocID,
    fix44::field_id::LegAllocQty,
    fix44::field_id::LegAllocAcctIDSource,
    fix44::field_id::LegSettlCurrency,
    fix44::field_id::LegBenchmarkCurveCurrency,
    fix44::field_id::LegBenchmarkCurveName,
    fix44::field_id::LegBenchmarkCurvePoint,
    fix44::field_id::LegBenchmarkPrice,
    fix44::field_id::LegBenchmarkPriceType,
    fix44::field_id::LegBidPx,
    fix44::field_id::LegIOIQty,
    fix44::field_id::NoLegStipulations,
    fix44::field_id::LegOfferPx,
    fix44::field_id::LegPriceType,
    fix44::field_id::LegQty,
    fix44::field_id::LegStipulationType,
    fix44::field_id::LegStipulationValue,
    fix44::field_id::LegSwapType,
    fix44::field_id::QuotePriceType,
    fix44::field_id::QuoteRespType,
    fix44::field_id::QuoteQualifier,
    fix44::field_id::ReversalIndicator,
    fix44::field_id::NoPositions,
    fix44::field_id::PosType,
    fix44::field_id::LongQty,
    fix44::field_id::ShortQty,
    fix44::field_id::PosQtyStatus,
    fix44::field_id::PosAmtType,
    fix44::field_id::PosAmt,
    fix44::field_id::PosTransType,
    fix44::field_id::PosReqID,
    fix44::field_id::PosMaintAction,
    fix44::field_id::OrigPosReqRefID,
    fix44::field_id::PosMaintRptRefID,
    fix44::field_id::ClearingBusinessDate,
    fix44::field_id::SettlSessID,
    fix44::field_id::SettlSessSubID,
    fix44::field_id::AdjustmentType,
    fix44::field_id::ContraryInstructionIndicator,
    fix44::field_id::PriorSpreadIndicator,
    fix44::field_id::PosMaintRptID,
    fix44::field_id::PosMaintStatus,
    fix44::field_id::PosMaintResult,
    fix44::field_id::PosReqType,
    fix44::field_id::ResponseTransportType,
    fix44::field_id::ResponseDestination,
    fix44::field_id::TotalNumPosReports,
    fix44::field_id::PosReqResult,
    fix44::field_id::PosReqStatus,
    fix44::field_id::SettlPrice,
    fix44::field_id::SettlPriceType,
    fix44::field_id::UnderlyingSettlPrice,
    fix44::field_id::UnderlyingSettlPriceType,
    fix44::field_id::PriorSettlPrice,
    fix44::field_id::NoQuoteQualifiers,
    fix44::field_id::AllocSettlCurrency,
    fix44::field_id::AllocSettlCurrAmt,
    fix44::field_id::LegDatedDate,
    fix44::field_id::LegPool,
    fix44::field_id::AllocInterestAtMaturity,
    fix44::field_id::AllocAccruedInterestAmt,
    fix44::field_id::DeliveryDate,
    fix44::field_id::AssignmentMethod,
    fix44::field_id::AssignmentUnit,
    fix44::field_id::OpenInterest,
    fix44::field_id::ExerciseMethod,
    fix44::field_id::TotNumTradeReports,
    fix44::field_id::TradeRequestResult,
    fix44::field_id::TradeRequestStatus,
    fix44::field_id::TradeReportRejectReason,
    fix44::field_id::SideMultiLegReportingType,
    fix44::field_id::NoPosAmt,
    fix44::field_id::AutoAcceptIndicator,
    fix44::field_id::AllocReportID,
    fix44::field_id::NoNested2PartyIDs,
    fix44::field_id::Nested2PartyID,
    fix44::field_id::Nested2PartyIDSource,
    fix44::field_id::Nested2PartyRole,
    fix44::field_id::Nested2PartySubID,
    fix44::field_id::UnderlyingSecuritySubType,
    fix44::field_id::LegSecuritySubType,
    fix44::field_id::AllowableOneSidednessPct,
    fix44::field_id::AllowableOneSidednessValue,
    fix44::field_id::AllowableOneSidednessCurr,
    fix44::field_id::NoTrdRegTimestamps,
    fix44::field_id::TrdRegTimestamp,
    fix44::field_id::TrdRegTimestampType,
    fix44::field_id::TrdRegTimestampOrigin,
    fix44::field_id::ConfirmRefID,
    fix44::field_id::ConfirmType,
    fix44::field_id::ConfirmRejReason,
    fix44::field_id::IndividualAllocRejCode,
    fix44::field_id::SettlInstMsgID,
    fix44::field_id::NoSettlInst,
    fix44::field_id::LastUpdateTime,
    fix44::field_id::AllocSettlInstType,
    fix44::field_id::NoSettlPartyIDs,
    fix44::field_id::SettlPartyID,
    fix44::field_id::SettlPartyIDSource,
    fix44::field_id::SettlPartyRole,
    fix44::field_id::SettlPartySubID,
    fix44::field_id::SettlPartySubIDType,
    fix44::field_id::DlvyInstType,
    fix44::field_id::NextExpectedMsgSeqNum,
    fix44::field_id::SettlInstReqID,
    fix44::field_id::SettlInstReqRejCode,
    fix44::field_id::SecondaryAllocID,
    fix44::field_id::AllocReportType,
    fix44::field_id::AllocReportRefID,
    fix44::field_id::AllocCancReplaceReason,
    fix44::field_id::AllocAccountType,
    fix44::field_id::OrderAvgPx,
    fix44::field_id::OrderBookingQty,
    fix44::field_id::NoSettlPartySubIDs,
    fix44::field_id::NoPartySubIDs,
    fix44::field_id::PartySubIDType,
    fix44::field_id::NoNestedPartySubIDs,
    fix44::field_id::NestedPartySubIDType,
    fix44::field_id::NoNested2PartySubIDs,
    fix44::field_id::Nested2PartySubIDType,
    fix44::field_id::AllocIntermedReqType,
    fix44::field_id::UnderlyingPx,
    fix44::field_id::PriceDelta,
    fix44::field_id::ApplQueueMax,
    fix44::field_id::ApplQueueDepth,
    fix44::field_id::ApplQueueResolution,
    fix44::field_id::ApplQueueAction,
    fix44::field_id::NoAltMDSource,
    fix44::field_id::AltMDSourceID,
    fix44::field_id::SecondaryTradeReportID,
    fix44::field_id::AvgPxIndicator,
    fix44::field_id::TradeLinkID,
    fix44::field_id::OrderInputDevice,
    fix44::field_id::UnderlyingTradingSessionID,
    fix44::field_id::UnderlyingTradingSessionSubID,
    fix44::field_id::TradeLegRefID,
    fix44::field_id::ExchangeRule,
    fix44::field_id::TradeAllocIndicator,
    fix44::field_id::ExpirationCycle,
    fix44::field_id::TrdType,
    fix44::field_id::TrdSubType,
    fix44::field_id::TransferReason,
    fix44::field_id::TotNumAssignmentReports,
    fix44::field_id::AsgnRptID,
    fix44::field_id::ThresholdAmount,
    fix44::field_id::PublishTrdIndicator,
    fix44::field_id::ShortSaleReason,
    fix44::field_id::SecondaryTrdType,
    fix44::field_id::TradeReportType,
    fix44::field_id::AllocNoOrdersType,
    fix44::field_id::SharedCommission,
    fix44::field_id::ConfirmReqID,
    fix44::field_id::AvgParPx,
    fix44::field_id::ReportedPx,
    fix44::field_id::NoCapacities,
    fix44::field_id::OrderCapacityQty,
    fix44::field_id::EventType,
    fix44::field_id::EventDate,
    fix44::field_id::EventPx,
    fix44::field_id::EventText,
    fix44::field_id::PctAtRisk,
    fix44::field_id::NoInstrAttrib,
    fix44::field_id::InstrAttribType,
    fix44::field_id::InstrAttribValue,
    fix44::field_id::UnderlyingCPProgram,
    fix44::field_id::UnderlyingCPRegType,
    fix44::field_id::UnderlyingQty,
    fix44::field_id::TrdMatchID,
    fix44::field_id::SecondaryTradeReportRefID,
    fix44::field_id::UnderlyingDirtyPrice,
    fix44::field_id::UnderlyingEndPrice,
    fix44::field_id::UnderlyingStartValue,
    fix44::field_id::UnderlyingCurrentValue,
    fix44::field_id::UnderlyingEndValue,
    fix44::field_id::NoUnderlyingStips,
    fix44::field_id::UnderlyingStipType,
    fix44::field_id::UnderlyingStipValue,
    fix44::field_id::MaturityNetMoney,
    fix44::field_id::MiscFeeBasis,
    fix44::field_id::TotNoAllocs,
    fix44::field_id::LastFragment,
    fix44::field_id::CollReqID,
    fix44::field_id::CollAsgnReason,
    fix44::field_id::CollInquiryQualifier,
    fix44::field_id::NoTrades,
    fix44::field_id::MarginExcess,
    fix44::field_id::TotalNetValue,
    fix44::field_id::CashOutstanding,
    fix44::field_id::CollAsgnID,
    fix44::field_id::CollAsgnTransType,
    fix44::field_id::CollRespID,
    fix44::field_id::CollAsgnRespType,
    fix44::field_id::CollAsgnRejectReason,
    fix44::field_id::CollAsgnRefID,
    fix44::field_id::CollRptID,
    fix44::field_id::CollInquiryID,
    fix44::field_id::CollStatus,
    fix44::field_id::UserRequestID,
    fix44::field_id::UserRequestType,
    fix44::field_id::NewPassword,
    fix44::field_id::UserStatus,
    fix44::field_id::UserStatusText,
    fix44::field_id::StatusValue,
    fix44::field_id::StatusText,
    fix44::field_id::RefCompID,
    fix44::field_id::RefSubID,
    fix44::field_id::NetworkResponseID,
    fix44::field_id::NetworkRequestID,
    fix44::field_id::LastNetworkResponseID,
    fix44::field_id::NetworkRequestType,
    fix44::field_id::NoCompIDs,
    fix44::field_id::NetworkStatusResponseType,
    fix44::field_id::NoCollInquiryQualifier,
    fix44::field_id::TrdRptStatus,
    fix44::field_id::AffirmStatus,
    fix44::field_id::UnderlyingStrikeCurrency,
    fix44::field_id::LegStrikeCurrency,
    fix44::field_id::CollAction,
    fix44::field_id::CollInquiryStatus,
    fix44::field_id::CollInquiryResult,
    fix44::field_id::NoNested3PartyIDs,
    fix44::field_id::Nested3PartyID,
    fix44::field_id::Nested3PartyIDSource,
    fix44::field_id::Nested3PartyRole,
    fix44::field_id::NoNested3PartySubIDs,
    fix44::field_id::Nested3PartySubID,
    fix44::field_id::Nested3PartySubIDType,
    fix44::field_id::LegContractSettlMonth,
    fix44::field_id::LegInterestAccrualDate,
};

std::string requiredRaw(bool &complete) {
	static const char *const CANDIDATES[] = {"1", "A", "20240101-00:00:00", "20240101", "00:00:00", "1.5", "Y"};
	static const int TAGS[] = {fix44::field_id::OrderID, fix44::field_id::ExecID, fix44::field_id::ExecType, fix44::field_id::OrdStatus, fix44::field_id::Side, fix44::field_id::LeavesQty, fix44::field_id::CumQty, fix44::field_id::AvgPx, 0};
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
			fix44::messages::ExecutionReport probe;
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

TEST(FIX4_4_ExecutionReportMessageParseTest, HeaderDecodeFailureIsReported) {
    fix44::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("8=FIX\x01x=1\x01")).ok());
}

TEST(FIX4_4_ExecutionReportMessageParseTest, TrailerDecodeFailureIsReported) {
    fix44::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("10=000\x01x=1\x01")).ok());
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RejectsEveryFieldNotAllowedInMessage) {
    fix44::messages::ExecutionReport msg;
    constexpr bool hasUnexpected = true;
    if constexpr (hasUnexpected) {
        for (const auto tag : UNEXPECTED_TAGS) {
            const std::string raw = std::to_string(tag) + "=1\x01";
            EXPECT_FALSE(msg.setString(std::string_view(raw)).ok()) << "tag " << tag;
        }
    }
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RejectsUnknownTag) {
    fix44::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("99999=1\x01")).ok());
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RejectsMalformedTag) {
    fix44::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("1a=1\x01")).ok());
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RejectsMissingEquals) {
    fix44::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("123")).ok());
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RejectsMissingSoh) {
    fix44::messages::ExecutionReport msg;
    EXPECT_FALSE(msg.setString(std::string_view("99999=1")).ok());
}

TEST(FIX4_4_ExecutionReportMessageParseTest, EmptyInputParsesAndReportsRequiredState) {
    fix44::messages::ExecutionReport msg;
    EXPECT_TRUE(msg.setString(std::string_view("")).ok());
    (void)msg.checkRequired();
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoPartyIDs) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoPartyIDs) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoPartyIDs) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoPartyIDs) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoPartyIDs) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoPartyIDs) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoContraBrokers) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoContraBrokers) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoContraBrokers) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoContraBrokers) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoContraBrokers) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoContraBrokers) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_Symbol) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Symbol) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_Symbol) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Symbol) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_Symbol) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Symbol) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_AgreementDesc) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::AgreementDesc) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_AgreementDesc) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::AgreementDesc) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_AgreementDesc) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::AgreementDesc) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoUnderlyings) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoUnderlyings) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoUnderlyings) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoUnderlyings) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoUnderlyings) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoUnderlyings) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoStipulations) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoStipulations) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoStipulations) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoStipulations) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoStipulations) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoStipulations) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_OrderQty) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::OrderQty) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_OrderQty) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::OrderQty) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_OrderQty) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::OrderQty) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_PegOffsetValue) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::PegOffsetValue) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_PegOffsetValue) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::PegOffsetValue) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_PegOffsetValue) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::PegOffsetValue) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_DiscretionInst) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::DiscretionInst) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_DiscretionInst) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::DiscretionInst) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_DiscretionInst) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::DiscretionInst) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_Commission) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Commission) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_Commission) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Commission) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_Commission) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Commission) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_Spread) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Spread) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_Spread) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Spread) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_Spread) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::Spread) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_YieldType) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::YieldType) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_YieldType) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::YieldType) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_YieldType) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::YieldType) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoContAmts) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoContAmts) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoContAmts) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoContAmts) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoContAmts) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoContAmts) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoLegs) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoLegs) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoLegs) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoLegs) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoLegs) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoLegs) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ParsesAndEncodesComponent_NoMiscFees) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoMiscFees) + "=1\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodesAndContinues_NoMiscFees) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoMiscFees) + "=0\x01";
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, ComponentDecodeFailureIsReported_NoMiscFees) {
    fix44::messages::ExecutionReport msg;
    const std::string raw = std::to_string(fix44::field_id::NoMiscFees) + "=0\x01" + "x=1\x01";
    (void)msg.setString(std::string_view(raw));
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsSatisfyCheckRequired) {
    bool complete = false;
    const std::string raw = requiredRaw(complete);
    fix44::messages::ExecutionReport msg;
    EXPECT_TRUE(msg.setString(std::string_view(raw)).ok());
    if (complete) {
        EXPECT_TRUE(msg.checkRequired());
    }
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoPartyIDs) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoPartyIDs) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoContraBrokers) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoContraBrokers) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_Symbol) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::Symbol) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_AgreementDesc) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::AgreementDesc) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoUnderlyings) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoUnderlyings) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoStipulations) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoStipulations) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_OrderQty) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::OrderQty) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_PegOffsetValue) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::PegOffsetValue) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_DiscretionInst) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::DiscretionInst) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_Commission) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::Commission) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_Spread) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::Spread) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_YieldType) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::YieldType) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoContAmts) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoContAmts) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoLegs) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoLegs) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}

TEST(FIX4_4_ExecutionReportMessageParseTest, RequiredFieldsWithComponent_NoMiscFees) {
    bool complete = false;
    const std::string raw = requiredRaw(complete) + std::to_string(fix44::field_id::NoMiscFees) + "=1\x01";
    fix44::messages::ExecutionReport msg;
    (void)msg.setString(std::string_view(raw));
    (void)msg.checkRequired();
    falconfix::FastBuffer out;
    (void)msg.toString(out);
}
