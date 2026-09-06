#ifndef USEREVENTFEED_H
#define USEREVENTFEED_H

#include <functional>
#include <nlohmann/json.hpp>

#include "WSTypes.h"

using json = nlohmann::json;

class UserEventFeed
{
public:
	using Callback = std::function<void(const WsUserEvent&)>;
	void setCallback(Callback cb);
	void parse(const json& message);

private:
	Callback callback_;
};

#endif