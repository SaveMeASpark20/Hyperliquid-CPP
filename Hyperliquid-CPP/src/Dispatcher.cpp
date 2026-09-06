#include "Dispatcher.h"
#include <iostream>

#include <nlohmann/json.hpp>

using json = nlohmann::json;


void Dispatcher::dispatch(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] == "trades")
	{
		tradeFeed_.parse(message);
	}

	if (message["channel"] == "bbo")
	{
		bboFeed_.parse(message);
	}

	if (message["channel"] == "l2Book")
	{
		l2BookFeed_.parse(message);
	}

	if (message["channel"] == "user")
	{
		userEventFeed_.parse(message);
	}

	if (message["channel"] == "userFills")
	{
		userFillsFeed_.parse(message);
	}

	if (message["channel"] == "candle")
	{
		candleFeed_.parse(message);
	}

	if (message["channel"] == "orderUpdates")
	{
		orderUpdateFeed_.parse(message);
	}

	if (message["channel"] == "userFundings")
	{
		userFundingFeed_.parse(message);
	}
	if (message["channel"] == "activeAssetCtx")
	{
		activeAssetCtxFeed_.parse(message);
	}

	//the spot and perp asset is same parse since on the documentation it said that it same activeAssetCtx but when i log i see the channel is different that's why i done this 
	if (message["channel"] == "activeSpotAssetCtx")
	{
		activeAssetCtxFeed_.parse(message);
	}

	if (message["channel"] == "activeAssetData")
	{
		activeAssetDataFeed_.parse(message);
	}

	if (message["channel"] == "userNonFundingLedgerUpdates")
	{
		userNonFundLedgerUpdatesFeed_.parse(message);
	}
}