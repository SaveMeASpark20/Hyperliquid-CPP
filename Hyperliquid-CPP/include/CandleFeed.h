#ifndef CANDLEFEED_H
#define CANDLEFEED_H

#include <functional>
#include <nlohmann/json.hpp>

#include "WSTypes.h"

using json = nlohmann::json;

class CandleFeed
{

public:
	using Callback = std::function<void(const Candle&)>;
	void  setCallback(Callback cb);
	void parse(const json& message);

private:
	Callback callback_;
};

#endif