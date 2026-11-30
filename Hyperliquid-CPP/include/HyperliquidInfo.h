#ifndef HYPERLIQUIDINFO_H
#define HYPERLIQUIDINFO_H

#include "HttpClient.h"
#include "HyperliquidConfig.h"
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;


class HyperliquidInfo
{
public:
	explicit HyperliquidInfo(const HpConfig& config);
	std::string spotUserState(std::string address);
	std::string infoRequest(const std::string& type, const std::optional<json>& otherInfos = std::nullopt);
	
private:
	HttpClient httpClient_;
};


#endif