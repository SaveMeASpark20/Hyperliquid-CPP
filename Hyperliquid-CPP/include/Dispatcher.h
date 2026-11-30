#ifndef	DISPATCHER_H
#define DISPATCHER_H

#include <iostream>
#include <nlohmann/json.hpp>

#include "TradeFeed.h"
#include "BBOFeed.h"
#include "L2BookFeed.h"
#include "UserEventFeed.h"
#include "UserFillsFeed.h"
#include "CandleFeed.h"
#include "OrderUpdateFeed.h"
#include "UserFundingFeed.h"
#include "ActiveAssetCtxFeed.h"
#include "ActiveAssetDataFeed.h"
#include "UserNonFundLedgerUpdatesFeed.h"

#include "AllMids.h"
#include <simdjson.h>


using json = nlohmann::json;

class Dispatcher
{
public:
	void dispatch(const json& message);
	//void routeIncomingMessage(const std::string& rawPayload, SharedMarketData& marketData);

	TradeFeed& tradeFeed()
	{
		return tradeFeed_;
	};

	BBOFeed& bboFeed()
	{
		return bboFeed_;
	};

	L2BookFeed& l2BookFeed()
	{
		return l2BookFeed_;
	};

	UserEventFeed& userEventFeed()
	{
		return userEventFeed_;
	};

	UserFillsFeed& userFillsFeed()
	{
		return userFillsFeed_;
	};

	CandleFeed& candleFeed()
	{
		return candleFeed_;
	};

	OrderUpdateFeed& orderUpdateFeed()
	{
		return orderUpdateFeed_;
	};

	UserFundingFeed& userFundingFeed()
	{
		return userFundingFeed_;
	};

	ActiveAssetCtxFeed& activeAssetCtxFeed()
	{
		return activeAssetCtxFeed_;
	};

	ActiveAssetDataFeed& activeAssetDataFeed()
	{
		return activeAssetDataFeed_;
	};

	UserNonFundLedgerUpdatesFeed& userNonFundLedgerUpdatesFeed()
	{
		return userNonFundLedgerUpdatesFeed_;
	};

private:
	TradeFeed tradeFeed_;
	BBOFeed bboFeed_;
	L2BookFeed l2BookFeed_;
	UserEventFeed userEventFeed_;
	UserFillsFeed userFillsFeed_;
	CandleFeed candleFeed_;
	OrderUpdateFeed orderUpdateFeed_;
	UserFundingFeed userFundingFeed_;
	ActiveAssetCtxFeed activeAssetCtxFeed_;
	ActiveAssetDataFeed activeAssetDataFeed_;
	UserNonFundLedgerUpdatesFeed userNonFundLedgerUpdatesFeed_;
};

#endif