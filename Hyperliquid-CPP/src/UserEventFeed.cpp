#include <iostream>

#include "UserEventFeed.h"


void UserEventFeed::setCallback(Callback cb)
{
	callback_ = std::move(cb);
}

void UserEventFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "user")
		return;

	const auto& userEvent = message["data"];

	std::cout << userEvent.dump(4) << "\n";

	std::cout << "userEvent size: " << userEvent.size() << "\n";

	WsUserEvent uEvent;

	if (userEvent.contains("fills") && !userEvent["fills"].is_null())
	{
		uEvent.fills.reserve(userEvent["fills"].size());
		for (const auto& fills : userEvent["fills"])
		{
			WsFill wsFill;
			wsFill.coin = fills["coin"];
			wsFill.px = fills["px"];
			wsFill.side = fills["side"];
			wsFill.startPosition = fills["startPosition"];
			wsFill.dir = fills["dir"];
			wsFill.closedPnl = fills["closedPnl"];
			wsFill.hash = fills["hash"];
			wsFill.oid = fills["oid"];
			wsFill.crossed = fills["crossed"];
			wsFill.fee = fills["fee"];
			wsFill.tid = fills["tid"];
			if (fills.contains("fillLiquidation") && !fills["fillLiquidation"].is_null())
			{
				wsFill.fillLiquidation.emplace();
				if (fills["fillLiquidation"].contains("liquidatedUser") && !fills["fillLiquidation"]["liquidatedUser"].is_null())
					wsFill.fillLiquidation->liquidatedUser = fills["fillLiquidation"]["liquidatedUser"];

				wsFill.fillLiquidation->markPx = fills["fillLiquidation"]["markPx"];
				wsFill.fillLiquidation->method = fills["fillLiquidation"]["method"];
			}

			uEvent.fills.push_back(std::move(wsFill));
		}

	}

	if (userEvent.contains("funding") && !userEvent["funding"].is_null())
	{
		uEvent.funding.emplace();
		uEvent.funding->time = userEvent["funding"]["time"];
		uEvent.funding->coin = userEvent["funding"]["coin"];
		uEvent.funding->usdc = userEvent["funding"]["usdc"];
		uEvent.funding->szi = userEvent["funding"]["szi"];
		uEvent.funding->fundingRate = userEvent["funding"]["fundingRate"];
	}

	if (userEvent.contains("liquidation") && !userEvent["liquidation"].is_null())
	{
		uEvent.liquidation.emplace();
		uEvent.liquidation->lid = userEvent["liquidation"]["lid"];
		uEvent.liquidation->liquidator = userEvent["liquidation"]["liqudated_user"];
		uEvent.liquidation->liquidated_ntl_pos = userEvent["liquidation"]["liquidated_ntl_pos"];
		uEvent.liquidation->liquidated_account_value = userEvent["liquidation"]["liquidated_account_value"];
	}

	if (callback_) callback_(uEvent);
}
