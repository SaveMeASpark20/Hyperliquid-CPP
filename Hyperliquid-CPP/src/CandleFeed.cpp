#include <iostream>
#include "CandleFeed.h"
#include "WSTypes.h"


void CandleFeed::setCallback(Callback cb)
{
	callback_ = std::move(cb);
}

void CandleFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "candle")
		return;

	const auto& candleTick = message["data"];

	std::cout << candleTick.dump()<< "\n";
	
	Candle candle;

	candle.t = candleTick["t"];
	candle.T = candleTick["t"];
	candle.s = candleTick["s"];
	candle.i = candleTick["i"];
	candle.o = candleTick["o"];
	candle.c = candleTick["c"];
	candle.h = candleTick["h"];
	candle.l = candleTick["l"];
	candle.v = candleTick["v"];
	candle.n = candleTick["n"];
	if (callback_) callback_(candle);
	
	
	//putting the 
}
