#ifndef ORDERUPDATEFEED_H
#define ORDERUPDATEFEED_H

#include <functional>
#include <nlohmann/json.hpp>

#include "WSTypes.h"

using json = nlohmann::json;

class OrderUpdateFeed
{
public:
	using Callback = std::function<void(const OrderUpdate&)>;
	void  setCallback(Callback cb);
	void parse(const json& message);

private:
	Callback callback_;
};

#endif