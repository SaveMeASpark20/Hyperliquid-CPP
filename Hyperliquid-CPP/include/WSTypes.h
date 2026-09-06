#ifndef TRADE_H
#define TRADE_H

#include <iostream>
#include <optional>
#include <vector>
#include <array>



struct Trade
{
	std::string coin;
	bool side;
	std::string px;
	std::string sz;
	std::string hash;
	uint64_t time;
	uint64_t tid;
	std::string buyer;
	std::string seller;
};

struct WsLevel {
	std::string px;
	std::string sz;
	uint64_t n;
};

struct WsBbo {
	std::string coin;
	uint64_t time;
	std::optional<WsLevel> bbo1;
	std::optional<WsLevel> bbo2;
};

struct WsBook {
	std::string coin;
	uint64_t time;
	std::vector<WsLevel> asks;
	std::vector<WsLevel> bids;
}; 


struct FillLiquidation {
	std::optional<std::string> liquidatedUser;
	uint64_t markPx;
	std::string method;
};

struct WsFill {
	std::string coin;
	std::string px;
	std::string side;
	uint64_t time;
	std::string startPosition;
	std::string dir;
	std::string closedPnl;
	std::string hash;
	uint64_t oid;
	bool crossed;
	std::string fee;
	uint64_t tid;
	std::optional<FillLiquidation> fillLiquidation;
	std::string feeToken;
	std::optional<std::string> builderFee;

};

struct WsUserFunding {
	uint64_t time;
	std::string coin;
	std::string usdc;
	std::string szi;
	std::string fundingRate;
};


struct WsLiquidation {
	uint64_t lid;
	std::string liquidator;
	std::string liquidated_user;
	std::string liquidated_ntl_pos;
	std::string liquidated_account_value;
};


struct WsUserEvent {
	std::vector<WsFill> fills;
	std::optional<WsUserFunding> funding;
	std::optional<WsLiquidation> liquidation;
};

struct WsUserFills {
	std::optional<bool> isSnapshot;
	std::string user;
	std::vector<WsFill> fills;
};


struct Candle {
	uint64_t t; // open millis
	uint64_t T; // close millis
	std::string s; // coin
	std::string i; // interval
	std::string o; // open price
	std::string c; // close price
	std::string h; // high price
	std::string l; // low price
	std::string v; // volume (base unit)
	uint64_t n; // number of trades
};


struct WsBasicOrder {
	std::string coin;
	std::string side;
	std::string limitPx;
	std::string sz;
	uint64_t oid;
	uint64_t timestamp;
	std::string origSz;
	std::optional<std::string>cloid;
};



struct OrderUpdate {
	WsBasicOrder order;
	std::string status; // https://hyperliquid.gitbook.io/hyperliquid-docs/for-developers/api/info-endpoint#query-order-status-by-oid-or-cloid
	uint64_t statusTimestamp;
};



struct SharedAssetCtx {
	std::string dayNtlVlm;
	std::string prevDayPx;
	std::string markPx;
	std::optional<std::string> midPx;
};

struct PerpsAssetCtx : public SharedAssetCtx //inheritance
{
	std::string funding;
	std::string openInterest;
	std::string oraclePx;
};

struct WsActiveAssetCtx
{
	std::string coin;
	PerpsAssetCtx ctx;
};

struct SpotAssetCtx : public SharedAssetCtx
{
	std::string circulatingSupply;
};

struct WsActiveSpotAssetCtx {
	std::string coin ;
	SpotAssetCtx ctx;
};

struct WsActiveAssetsSpotOrPerp {
	std::optional<WsActiveSpotAssetCtx> spotAsset;
	std::optional<WsActiveAssetCtx> perpAsset;
};

struct Leverage {
	std::string type;
	uint64_t value;
};

struct WsActiveAssetData {
	std::string user;
	std::string coin;
	Leverage leverage; //no interface of Leverage;
	std::array<std::string, 2> maxTradeSzs;
	std::array<std::string, 2> availableToTrade;
};

#endif