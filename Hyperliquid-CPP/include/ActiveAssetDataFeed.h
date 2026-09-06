#ifndef ACTIVEASSETDATAFEED_H
#define ACTIVEASSETDATAFEED_H

#include <iostream>
#include <nlohmann/json.hpp>
#include "WSTypes.h"

#include <functional>

using json = nlohmann::json;

class ActiveAssetDataFeed
{
public:
	using Callback = std::function<void(const WsActiveAssetData&)>;

	void setCallback(Callback cb);

	void parse(const json& message);
private:
	Callback callback_;
};

#endif
