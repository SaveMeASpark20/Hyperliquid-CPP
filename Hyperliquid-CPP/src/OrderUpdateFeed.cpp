#include <iostream>

#include "OrderUpdateFeed.h"

void OrderUpdateFeed::setCallback(Callback cb)
{
	callback_ = std::move(cb);
}

void OrderUpdateFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "orderUpdates")
		return;

	const auto& orderUpdate = message["data"];

	std::cout << orderUpdate.dump();

	for (const auto& update : orderUpdate) 
	{
		OrderUpdate ordUpd;
		ordUpd.order.coin = update["order"]["coin"];
		ordUpd.order.side = update["order"]["side"];
		ordUpd.order.limitPx = update["order"]["limitPx"];
		ordUpd.order.sz = update["order"]["sz"];
		ordUpd.order.oid = update["order"]["oid"];
		ordUpd.order.timestamp = update["order"]["timestamp"];
		ordUpd.order.origSz = update["order"]["origSz"];

		if (update
			["order"]["cloid"].is_null())
			ordUpd.order.cloid = update["order"]["cloid"];

		ordUpd.status = update["status"];
		ordUpd.statusTimestamp = update["statusTimestamp"];

		if (callback_) callback_(ordUpd);
	}
	
	
}
