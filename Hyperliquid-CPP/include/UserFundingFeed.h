#ifndef USERFUNDINGFEED_H
#define USERFUNDINGFEED_H

#include <functional>
#include <nlohmann/json.hpp>

#include "WSTypes.h"

using json = nlohmann::json;

class UserFundingFeed
{
public:
	using Callback = std::function<void(const WsUserFunding&)>;
	void setCallback(Callback cb);
	void parse(const json& message);

private:
	Callback callback_;
};


#endif