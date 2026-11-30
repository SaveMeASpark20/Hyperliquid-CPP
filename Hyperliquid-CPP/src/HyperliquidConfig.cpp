#include "HyperliquidConfig.h"

#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>


using json = nlohmann::json;

HpConfig HyperliquidConfigLoader::load(
	const std::string& path)
{
	std::ifstream file(path);
	if (!file.is_open())
	{
		throw std::runtime_error(
			"Cannot open config file:" + path
		);
	}

	json j;
	file >> j;

	HpConfig config;

	config.isMainnet = j.at("is_mainnet").get<bool>();

	config.apiHost = j.at("api_host").get<std::string>();
	config.wsHost = j.at("ws_host").get<std::string>();

	//FOR THE MEAN TIME I WILL INCLUDE THE PRIVATE_KEY HERE SINCE I DON'T KNOW HOW TO SECURE THAT.

	config.apiKey = j.at("API_KEY").get<std::string>();
	config.walletAddress = j.at("WALLET_ADDRESS").get<std::string>();


	return config;
}
