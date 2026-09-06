#ifndef USERFILL_H
#define USERFILL_H

#include <functional>
#include <nlohmann/json.hpp>

#include "WSTypes.h"

using json = nlohmann::json;

class UserFillsFeed
{
public:
	using Callback = std::function<void(const WsUserFills&)>;
	void setCallback(Callback cb);
	void parse(const json& message);

private:
	Callback callback_;
};


#endif