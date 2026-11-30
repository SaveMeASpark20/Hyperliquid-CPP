#include "HyperliquidInfo.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;


HyperliquidInfo::HyperliquidInfo(const HpConfig& config)
	:httpClient_(config)
{
};

std::string HyperliquidInfo::spotUserState(std::string address)
{
	json payload = {
		{"type", "spotClearinghouseState"},
		{"user", address}
	};

	std::string response = httpClient_.post("/info", payload.dump());
	return response;
};

std::string HyperliquidInfo::infoRequest(const std::string& type, const std::optional<json>& otherInfos)
{
	
	json payload = {
		{"type", type}
	};

	if (otherInfos)
		payload.update(*otherInfos);

	return httpClient_.post("/info", payload.dump());	 
}



