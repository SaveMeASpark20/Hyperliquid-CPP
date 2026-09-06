#ifndef ACTIVEASSETCTXFEED_H
#define ACTIVEASSETCTXFEED_H

#include <iostream>
#include <nlohmann/json.hpp>
#include "WSTypes.h"

#include <functional>

using json = nlohmann::json;

class ActiveAssetCtxFeed
{
public:
	using Callback = std::function<void(const WsActiveAssetsSpotOrPerp&)>;

	void setCallback(Callback cb);

	void parse(const json& message);
private:
	Callback callback_;
};

#endif
