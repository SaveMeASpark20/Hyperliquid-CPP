//#ifndef ALLMID_H
//#define ALLMID_H
//#include <iostream>
//#include <string>
//#include <string_view>
//#include <vector>
//#include <utility>
//#include <cmath>
//#include <unordered_map>
//#include <shared_mutex>
//#include <mutex>
//#include <chrono>
//#include <charconv>
//#include <simdjson.h>
//
//#include "HyperliquidClient.h" 
//#include "HyperliquidInfo.h" 
//
//struct MarketPrice
//{
//	double midPrice = 0.0;
//	long long localTimestampMs = 0;
//	bool valid = false;
//};
//
//struct TokenPriceState 
//{
//	MarketPrice spot;
//	MarketPrice perp;
//};
//
//enum class MarketType
//{
//	Spot,
//	Perpetual,
//	Unknown
//};
//
//struct AssetMetaData {
//	std::string cleanName;
//	MarketType marketType = MarketType::Unknown;
//
//	int assetId = -1;
//	int priceDecimals = 5;
//	int sizeDecimals = 0;
//};
//
//struct SpotMarketRecord
//{
//	std::string name;
//	int marketIndex;
//	int baseIndex;
//	int quoteIndex;
//};
//
//class SharedMarketData 
//{
//private:
//	std::unordered_map<std::string, TokenPriceState> priceMatrix;
//	std::unordered_map<std::string, AssetMetaData> registryMap;
//	//std::unordered_map<std::string, std::string> spotIndexToCleanName;
//	mutable std::shared_mutex rwMutex; //allows to change in const function
//	HyperliquidInfo hyperliquidInfo_;
//public:
//	//SharedMarketData()
//	//{
//	//	registryMap["PURR/USDC"] = { "PURR", MarketType::Spot, 10000, 5, 0};
//	//	registryMap["PURR"] = { "PURR", MarketType::Perpetual, 152, 5, 0 };
//	//};
//
//	
//
//	bool resolveMetadata(std::string_view rawKey, AssetMetaData& outMeta) const
//	{
//		std::shared_lock lock(rwMutex);
//		auto it = registryMap.find(std::string(rawKey));
//		if (it != registryMap.end())
//		{
//			outMeta = it->second;
//			return true;
//		}
//		return false;
//	}
//	
//
//
//	//Fast runtime updates
//	void updatePrice(const AssetMetaData& meta, double price, long long ts)
//	{
//		std::unique_lock lock(rwMutex);
//		auto& state = priceMatrix[meta.cleanName];
//
//		switch (meta.marketType)
//		{
//		case MarketType::Spot:
//			state.spot.midPrice = price;
//			state.spot.localTimestampMs = ts;
//			state.spot.valid = true;
//			break;
//
//		case MarketType::Perpetual:
//			state.perp.midPrice = price;
//			state.perp.localTimestampMs = ts;
//			state.perp.valid = true;
//			break;
//
//		case MarketType::Unknown:
//			return;
//		}
//		
//	};
//
//	void getAllPriceStates(std::vector<std::pair<std::string, TokenPriceState>>& out)
//	{
//		std::shared_lock lock(rwMutex);
//
//		out.clear();
//		out.reserve(priceMatrix.size());
//
//		for (const auto& [tokenName, state] : priceMatrix)
//		{
//			out.emplace_back(tokenName, state);
//		}
//
//	};
//
//	bool bootstrapExchangeMetadata(SharedMarketData& marketData, std::string body)
//	{
//		try
//		{
//			std::cout << "[Bootstrap] Downloading klive asset metadata universes...\n";
//
//			std::string response = hyperliquidInfo_.infoRequest(body);
//
//			simdjson::ondemand::parser parser;
//			simdjson::padded_string json_buffer(response);
//			simdjson::ondemand::document doc = parser.iterate(json_buffer);
//			
//			int index = 0;
//			if (body == "meta")
//			{
//				//std::cout << "spot meta " << doc << "\n";
//
//				simdjson::ondemand::array universe = doc["universe"].get_array();
//
//				for (auto token : universe)
//				{
//					//registryMap["PURR/USDC"] = { "PURR", MarketType::Spot, 10000, 5, 0 };
//
//					std::string_view name = token["name"].get_string();
//					int szDecimals = token["szDecimals"].get_int64();
//
//					registryMap[std::string(name)] = {
//						std::string(name), MarketType::Perpetual, index, 5,
//						szDecimals
//					};
//
//					std::cout << "Asset ID: " << index << ", Name: " << name << "\n";
//
//					++index;
//				}
//				
//			}
//			else if (body == "spotMeta")
//			{
//				//std::cout <<"spot meta " << doc << "\n";
//
//				std::vector<SpotMarketRecord> markets;
//				std::unordered_map<int, std::string> tokenNames;
//				std::unordered_map<int, int> tokenSzDecimals;
//
//				// PASS 1: Read universe first.
//				auto universeResult = doc.find_field_unordered("universe");
//				auto universe = universeResult.get_array();
//
//				for (auto market : universe)
//				{
//					std::string name(
//						market["name"].get_string().value());
//
//					int marketIndex = static_cast<int>(
//						market["index"].get_int64().value());
//
//					auto refs = market["tokens"].get_array();
//					auto it = refs.begin();
//
//					int baseIndex = static_cast<int>(
//						(*it).get_int64().value());
//
//					++it;
//
//					int quoteIndex = static_cast<int>(
//						(*it).get_int64().value());
//
//					markets.push_back({
//						name, marketIndex, baseIndex, quoteIndex
//						});
//				}
//
//				// PASS 2: Read tokens after universe.
//				auto tokensResult = doc.find_field_unordered("tokens");
//				auto tokens = tokensResult.get_array();
//
//				for (auto token : tokens)
//				{
//					int index = static_cast<int>(
//						token["index"].get_int64().value());
//
//					std::string name(
//						token["name"].get_string().value());
//
//					int szDecimals = static_cast<int>(
//						token["szDecimals"].get_int64().value());
//
//					tokenNames[index] = name;
//					tokenSzDecimals[index] = szDecimals;
//				}
//
//				// PASS 3: Resolve market token indices and build registryMap.
//				for (const auto& market : markets)
//				{
//					auto baseIt = tokenNames.find(market.baseIndex);
//					auto quoteIt = tokenNames.find(market.quoteIndex);
//
//					if (baseIt == tokenNames.end() ||
//						quoteIt == tokenNames.end())
//					{
//						continue;
//					}
//
//					const std::string& baseName = baseIt->second;
//					const std::string& quoteName = quoteIt->second;
//
//					// Keep only USDC-quoted markets for this strategy.
//					if (quoteName != "USDC")
//					{
//						continue;
//					}
//
//					auto decimalsIt = tokenSzDecimals.find(market.baseIndex);
//					if (decimalsIt == tokenSzDecimals.end())
//					{
//						continue;
//					}
//
//					AssetMetaData metadata{};
//					if (baseName[0] == 'U')
//					{
//						metadata.cleanName = baseName.substr(1);
//						std::cout << metadata.cleanName;
//					}
//					else metadata.cleanName = baseName;
//
//					metadata.cleanName = baseName;
//					metadata.marketType = MarketType::Spot;
//					metadata.assetId = 10000 + market.marketIndex;
//					metadata.sizeDecimals = decimalsIt->second;
//
//					registryMap[market.name] = metadata;
//
//					
//					std::cout << market.name
//						<< " | Base: " << baseName
//						<< " | Quote: " << quoteName
//						<< " | Asset ID: " << metadata.assetId
//						<< '\n';
//				}
//				
//			}
//
//
//			//for (auto token : tokensArray)
//			//{
//			//	std::string_view name = token["name"].get_string();
//			//	int index = static_cast<int>(token["index"].get_int64());
//			//	int szDecimals = static_cast<int>(token["szDecimals"].get_int64());
//
//			//	tokenIndexMap[index] = { std::string(name), szDecimals };
//			//}
//
//			//simdjson::ondemand::array universes = doc["spotMarkets"].get_array();
//
//			//for (auto market : universes)
//			//{
//			//	std::string_view rawSpotName = market["name"].get_string();
//			//	int index = static_cast<int>(market["index"].get_int64());
//
//			//	std::string wireSpotKey = "@" + std::to_string(index);
//
//			//	simdjson::ondemand::array tokens = market["tokens"].get_array();
//
//			//	auto firstTokenIt = tokens.begin();
//			//	int baseTokenIdx = static_cast<int>((*firstTokenIt).get_int64());
//
//			//	if (tokenIndexMap.find(baseTokenIdx) != tokenIndexMap.end())
//			//	{
//			//		auto& pairInfo = tokenIndexMap[baseTokenIdx];
//			//		std::string cleanTicker = pairInfo.first;
//			//		int szDec = pairInfo.second;
//
//			//		int pxDec = std::max(0, 8 - szDec);
//
//			//		marketData.registerAsset(wireSpotKey, cleanTicker, pxDec, szDec);
//			//		marketData.registerAsset(std::string(rawSpotName), cleanTicker, pxDec, szDec);
//
//			//		int perpPxDec = std::max(0, 6 - szDec);
//			//		marketData.registerAsset(cleanTicker + "-PERP", cleanTicker, perpPxDec, szDec);
//			//		marketData.registerAsset(cleanTicker, cleanTicker, perpPxDec, szDec);
//			//	}
//			//}
//
//			std::cout << "[Boostrap] Success! Mapped active spot symbols to matching perps.\n";
//			return true;	
//		}
//		catch (const std::exception& e)
//		{
//			std::cerr << "[Boostrap Failure] Core exception: " << e.what() << "\n";
//			return false;
//		}
//	}
//
//};
//
//
//class ExecuteManager
//{
//private:
//public:
//	static inline std::string formatPriceForExchange(double price, int maxDecimals)
//	{
//		char buffer[32];
//
//		auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), price, std::chars_format::fixed, maxDecimals);
//
//		if (ec == std::errc())
//		{
//			return std::string(buffer, ptr - buffer);
//		}
//
//		return "";
//	};
//
//	static void executeDualLegBasisTrade(const std::string& cleanName, double spotMid, double perpMid, double apr, const AssetMetaData& meta)
//	{
//		constexpr double slippagePadding = 0.001;
//
//		double finalSpotBuyPrice = 0.0;
//		double finalPerpShortPrice = 0.0;
//
//		if (apr > 0.0)
//		{
//			finalSpotBuyPrice = spotMid * (1.0 + slippagePadding);
//			finalPerpShortPrice = perpMid * (1.0 - slippagePadding);
//		}
//		else {
//			finalSpotBuyPrice = spotMid * (1.0 - slippagePadding);
//			finalPerpShortPrice = perpMid * (1.0 + slippagePadding);
//		}
//
//		std::string spotPxStr = formatPriceForExchange(finalSpotBuyPrice, meta.priceDecimals);
//
//		std::string perpPxStr = formatPriceForExchange(finalPerpShortPrice, meta.priceDecimals);
//
//		double targetSize = 10;
//		double targetSpotSzBasePrice = (targetSize / finalSpotBuyPrice) + 0.5;
//		double targetPerpSzBasePrice = (targetSize / finalPerpShortPrice) + 0.5;
//		
//		std::string spotSzStr = formatPriceForExchange(targetSpotSzBasePrice, meta.sizeDecimals);
//		std::string perpSzStr = formatPriceForExchange(targetPerpSzBasePrice, meta.sizeDecimals);
//
//		std::cout << "[Target Action] "
//			<< (apr > 0.0 ? "LONG SPOT + SHORT PERP" : "SHORT SPOT + LONG PERP")
//			<< " | Asset: " << cleanName
//			<< " | Spot Target: $ " << spotPxStr
//			<< " | Perp Target: $ " << perpPxStr
//			<< " | Spot Size trade: $" << spotSzStr
//			<< " | Perp Size trade: $" << perpSzStr;
//
//		HyperliquidClient client;
//
//		OrderWire spotOrder;
//
//		spotOrder.asset = 10000;
//		spotOrder.is_buy = true;
//		spotOrder.px = spotPxStr;
//		spotOrder.sz = spotSzStr;
//		spotOrder.reduce_only = false;
//		spotOrder.tif = "Ioc";
//
//		OrderWire perpOrder;
//		perpOrder.asset = 152;
//		perpOrder.is_buy = false;
//		perpOrder.px = perpPxStr;
//		perpOrder.sz = perpSzStr;
//		perpOrder.reduce_only = false;
//		perpOrder.tif = "Ioc";
//
//
//		client.placeOrder(spotOrder);
//		client.placeOrder(perpOrder);
//	}
//
//};
//
////High-speed string parsing engine
//class AllMidsParser {
//private:
//	//Fast string_view to primitive conversion tool that skips memory heap copying
//	static inline double fast_atof(std::string_view sv)
//	{
//		double value = 0.0;
//		auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
//
//		if (ec == std::errc())
//		{
//			return value;
//		}
//		return 0.0;
//	}
//
//	//static void calculateBasisMetrics(const std::string& cleanName, double perpPrice, const SharedMarketData& marketData)
//	//{
//	//	double spotPrice = marketData.getPrice(cleanName);
//
//	//	if (spotPrice <= 0.0) return;
//
//	//	double premiumRaw = perpPrice - spotPrice;
//	//	double premiumPercent = (premiumRaw / spotPrice) * 100.0;
//	//	double annualizedAPR = premiumPercent * 365.0;
//
//	//	if (std::abs(annualizedAPR) >= 15.0) {
//	//		std::cout << "[BASIC SIGNAL] ASSET: " << cleanName
//	//			<< " | Spot: $" << spotPrice << " | Perp $" << perpPrice
//	//			<< " | APR: " << annualizedAPR << "%\n";
//	//		//AssetMetaData meta;
//	//		//ExecuteManager::executeDualLegBasisTrade(cleanName, spotPrice, perpPrice, annualizedAPR, meta);
//
//	//	}
//	//}
//public:
//	static void processPayload(const std::string& rawPayload, SharedMarketData& marketData)
//	{
//		//1. Reuse a parser on this thread.
//		thread_local simdjson::ondemand::parser parser;
//
//		//2. Prepare the padded JSON input.
//		simdjson::padded_string json_buffer(rawPayload);
//		
//		try 
//		{
//			//3. Parse the WebSocket message.
//			auto doc = parser.iterate(json_buffer);
//
//			//4. Ignore messages from other channels
//			std::string_view channel = doc["channel"].get_string();
//
//			if (channel != "allMids")
//				return;
//
//			//local receive timestam in milliseconds.
//			const long long currentTs = std::chrono::duration_cast<std::chrono::milliseconds>(
//				std::chrono::system_clock::now()
//				.time_since_epoch()
//			).count();
//
//			// 5. Navigate to data["mids"].
//			auto dataObj = doc["data"].get_object();
//			auto midsRecord = dataObj["mids"].get_object();
//
//
//			// 6. Parse each market price exactly once.
//			for (auto field : midsRecord)
//			{
//				const std::string_view rawKey = field.unescaped_key();
//				const std::string_view priceStr = field.value().get_string();
//
//				const double midPrice = fast_atof(priceStr);
//
//				if (!std::isfinite(midPrice) || midPrice <= 0.0)
//					continue;
//
//				// 7. Resolve rawKey using registryMap.
//				AssetMetaData meta;
//				// 8. Parse and validate the price.
//				if (!marketData.resolveMetadata(rawKey, meta))
//					continue;
//
//				// 9. Update spot or perp based on meta.marketType.
//				marketData.updatePrice(meta, midPrice, currentTs);
//			}
//			// 10. Read a consistent snapshot of both prices.
//			std::vector<std::pair<std::string, TokenPriceState>> states;
//			marketData.getAllPriceStates(states);
//
//			for (const auto& [tokenName, state] : states)
//			{
//			// 11. Reject invalid or stale data.
//				if (!state.spot.valid || !state.perp.valid)
//					continue;
//
//				const long long spotAge = currentTs - state.spot.localTimestampMs;
//
//				const long long perpAge = currentTs - state.perp.localTimestampMs;
//
//				constexpr long long MAX_AGE_MS = 1000;
//
//				if (spotAge < 0 || perpAge < 0)
//					continue;
//
//				if (spotAge > MAX_AGE_MS || perpAge > MAX_AGE_MS)
//					continue;
//
//				const double spotPrice = state.spot.midPrice;
//				const double perpPrice = state.perp.midPrice;
//
//				// 11 Calculate the  basis.
//				const double basis = perpPrice - spotPrice;
//				const double basisPct = (basis / spotPrice) * 100.0;
//
//				std::cout
//					<< tokenName
//					<< " | Spot: " << spotPrice
//					<< " | Perp: " << perpPrice
//					<< " | Basis: " << basis
//					<< " | Basis % " << basisPct << "%\n";
//			}
//		}
//		catch(const simdjson::simdjson_error& e)
//		{
//			std::cerr << "Parser Layer Fault: " << e.what() << "\n";
//		}
//		
//	}
//	//static void processPayload(const std::string& rawPayload, SharedMarketData& marketData)
//	//{
//	//	//Thread-local allocation prevents the loop from trashing allocation on the system stack
//	//	thread_local simdjson::ondemand::parser parser;
//	//	simdjson::padded_string json_buffer(rawPayload);
//
//	//	try {
//	//		simdjson::ondemand::document doc = parser.iterate(json_buffer);
//
//	//		std::string_view channel = doc["channel"].get_string();
//
//	//		if(channel == "allMids")
//	//		{
//	//			long long currentTs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
//
//	//			//nested tree layers matching hyperliquid's data payload spec
//
//	//			simdjson::ondemand::object dataObj = doc["data"].get_object();
//	//			simdjson::ondemand::object midsRecord = dataObj["mids"].get_object();
//
//
//
//	//		/*	struct ParsedPerp { std::string cleanName; double price; };
//	//			thread_local std::vector<ParsedPerp> perpsBatch;
//	//			perpsBatch.clear(); */
//	//			
//	//			for (auto field : midsRecord)
//	//			{
//	//				std::string_view rawKey = field.unescaped_key();
//	//				std::string_view priceStr = field.value().get_string();
//
//	//				double midPrice = fast_atof(priceStr);
//
//	//				if (!std::isfinite(midPrice) || midPrice <= 0.0) continue;
//
//	//				//1. resolve raw keys: @107 -> HYPE
//	//				//std::string cleanName = marketData.resolveToCleanName(rawKey);
//
//
//	//				//std::string cleanName;
//	//				AssetMetaData meta;
//
//	//				if (!marketData.resolveMetadata(rawKey, meta))
//	//				{
//	//					continue;
//	//				}
//	//				//else 
//	//				//{
//	//				//	cleanName = std::string(rawKey);
//	//				//}
//
//	//				//std::cout << "clean name: ", cleanName;
//
//	//				marketData.updatePrice(meta, midPrice, currentTs);
//	//				if (rawKey[0] != '@' && rawKey != "PURR/USDC" && rawKey != "USDC")
//	//				{
//	//					perpsBatch.push_back({ cleanName, midPrice });
//	//				}
//	//				//if (midPrice > 0.0)
//	//				//{
//	//				//	marketData.updatePrice(tokenName, midPrice, currentTs);
//	//				//}
//	//			}
//	//			for (const auto& perp : perpsBatch)
//	//			{
//
//	//				calculateBasisMetrics(perp.cleanName, perp.price, marketData);
//	//			}
//
//
//	//		}
//	//	}
//	//	catch (const simdjson::simdjson_error& e) {
//	//		std::cerr << "Parser Layer Fault: " << e.what() << "\n";
//	//	}
//	//}
//};
//
//
//
//#endif