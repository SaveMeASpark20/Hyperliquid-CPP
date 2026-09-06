#ifndef USERFUNDLEDGERUPDATESFEED_H
#define USERFUNDLEDGERUPDATESFEED_H

#include <functional>
#include <nlohmann/json.hpp>

using json = nlohmann::json;



struct WsDeposit {
	std::string type; //"deposit";
	std::string usdc; //
};

struct WsWithdraw {
	std::string type; //"withdraw";
	std::string usdc;
	uint64_t nonce;
	std::string fee;
};

struct WsInternalTransfer {
	std::string type; //"internalTransfer";
	std::string usdc;
	std::string user;
	std::string destination;
	std::string fee;
};

struct WsSubAccountTransfer {
	std::string type; //"subAccountTransfer"
	std::string usdc;
	std::string user;
	std::string destination;
};

struct LiquidatedPosition {
	std::string coin;
	std::string szi;
};

struct WsLedgerLiquidation {
	std::string type; //"liquidation";
	// NOTE: for isolated positions this is the isolated account value
	std::string accountValue;
	std::string leverageType; //"Cross" | "Isolated";
	std::vector<LiquidatedPosition> liquidatedPositions;
};

struct WsVaultDelta {
	std::string type; // "vaultCreate" | "vaultDeposit" | "vaultDistribution";
	std::string vault;
	std::string usdc;
};

struct WsVaultWithdrawal {
	std::string type; // "vaultWithdraw";
	std::string vault;
	std::string user;
	std::string requestedUsd;
	std::string commission;
	std::string closingCost;
	std::string basis;
	std::string netWithdrawnUsd;
};

struct WsVaultLeaderCommission {
	std::string type; // "vaultLeaderCommission";
	std::string user;
	std::string usdc;
};

struct WsSpotTransfer {
	std::string type; // "spotTransfer";
	std::string token;
	std::string amount;
	std::string usdcValue;
	std::string user;
	std::string destination;
	std::string fee;
};

struct WsAccountClassTransfer {
	std::string type; // "accountClassTransfer";
	std::string usdc;
	std::string toPerp;
};

struct WsSpotGenesis {
	std::string type; //"spotGenesis";
	std::string token;
	std::string amount;
};

struct WsRewardsClaim {
	std::string type; // "rewardsClaim";
	std::string amount;
};

struct WsLedgerUpdate {
	std::optional<WsDeposit> wsDeposit;
	std::optional<WsWithdraw> wsWithdraw;
	std::optional<WsInternalTransfer> wsInternalTransfer;
	std::optional<WsSubAccountTransfer> wsSubAccountTransfer;
	std::optional<WsLedgerLiquidation> wsLedgerLiquidation;
	std::optional<WsVaultDelta> wsVaultDelta;
	std::optional<WsVaultWithdrawal> wsVaultWithdrawal;
	std::optional<WsVaultLeaderCommission> wsVaultLeaderCommission;
	std::optional<WsSpotTransfer> wsSpotTransfer;
	std::optional<WsAccountClassTransfer> wsAccountClassTransfer;
	std::optional<WsSpotGenesis> wsSpotGenesis;
	std::optional<WsRewardsClaim> wsRewardsClaim;
};

struct WsUserNonFundingLedgerUpdate {
	uint64_t time;
	std::string hash;
	WsLedgerUpdate delta;
};

class UserNonFundLedgerUpdatesFeed
{

public:
	using Callback = std::function<void(const WsUserNonFundingLedgerUpdate&)>;
	void setCallback(Callback cb);
	void parse(const json& message);

private:
	Callback callback_;
};


#endif