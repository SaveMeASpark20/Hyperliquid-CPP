#include <iostream>
#include "UserFundingFeed.h"
#include "WSTypes.h"

void UserFundingFeed::setCallback(Callback cb)
{
	callback_ = std::move(cb);
}

void UserFundingFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "userFundings")
		return;

	const auto& userFunding = message["data"];


	const auto& fundings = userFunding["fundings"];

	for (const auto& userFunding : fundings)
	{
		WsUserFunding uFunding;

		uFunding.time = userFunding["time"];
		uFunding.coin = userFunding["coin"];
		uFunding.usdc = userFunding["usdc"];
		uFunding.szi = userFunding["szi"];
		uFunding.fundingRate = userFunding["fundingRate"];

		if (callback_)
			callback_(uFunding);
	}
}

