#ifndef HYPERLIQUID_CONFIG
#define HYPERLIQUID_CONFIG

//namespace HPConfig {
//    inline constexpr std::string_view HOST = "api.hyperliquid.xyz";
//    inline constexpr int PORT = 443;
//    inline constexpr bool IS_MAINNET = false;
//
//}

#include <string>

struct HpConfig {
	bool isMainnet = false;

	std::string apiHost;
	std::string wsHost;
	std::string apiPort = "443";
	std::string apiKey;
	std::string walletAddress;

};

class HyperliquidConfigLoader {
public:
	static HpConfig load(
		const std::string& path = "config.json"
	);
};

#endif