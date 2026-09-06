#include <iostream>
#include "UserFillsFeed.h"
#include "WSTypes.h"

void UserFillsFeed::setCallback(Callback cb)
{
	callback_ = std::move(cb);
}

void UserFillsFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "userFills")
		return;

	const auto& userFills = message["data"];

	std::cout << userFills.dump(4) << "\n";

	WsUserFills uFills;
	uFills.user = userFills["user"];
	
	if (userFills.contains("isSnapshot") && !userFills["isSnapshot"].is_null())
	uFills.isSnapshot = userFills["isSnapshot"];

	uFills.fills.reserve(userFills["fills"].size());

	for (const auto& fills : userFills["fills"])
	{
		uFills.fills.emplace_back();
		auto& uFill = uFills.fills.back();
		uFill.coin = fills["coin"];
		uFill.px = fills["px"];
		uFill.side = fills["side"];
		uFill.startPosition = fills["startPosition"];
		uFill.dir = fills["dir"];
		uFill.closedPnl = fills["closedPnl"];
		uFill.hash = fills["hash"];
		uFill.oid = fills["oid"];
		uFill.crossed = fills["crossed"];
		uFill.fee = fills["fee"];
		uFill.tid = fills["tid"];

		if (fills.contains("fillLiquidation") && !fills["fillLiquidation"].is_null())
		{
			uFill.fillLiquidation.emplace();
			if (fills["fillLiquidation"].contains("liquidatedUser") && !fills["fillLiquidation"]["liquidatedUser"].is_null())
				uFill.fillLiquidation->liquidatedUser = fills["fillLiquidation"]["liquidatedUser"];

			uFill.fillLiquidation->markPx = fills["fillLiquidation"]["markPx"];
			uFill.fillLiquidation->method = fills["fillLiquidation"]["method"];
		}
		uFill.feeToken = fills["feeToken"];
		if (fills.contains("builderFee") && !fills["builderFee"].is_null())
		{
			uFill.builderFee = fills["builderFee"];
		}
	}

	if (callback_) callback_(uFills);
}

