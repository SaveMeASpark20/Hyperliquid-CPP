#include <iostream>
#include "UserNonFundLedgerUpdatesFeed.h"
#include "WSTypes.h"

void UserNonFundLedgerUpdatesFeed::setCallback(Callback cb)
{
	callback_ = std::move(cb);
}

void UserNonFundLedgerUpdatesFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "userNonFundingLedgerUpdates")
		return;

	const auto& nonFundingUpdates = message["data"]["nonFundingLedgerUpdates"];

	std::cout << nonFundingUpdates.dump(4) << "\n";

	for (const auto& nonFundUpdate : nonFundingUpdates)
	{
		WsUserNonFundingLedgerUpdate nonFund;

		nonFund.time = nonFundUpdate["time"];
		nonFund.hash = nonFundUpdate["hash"];
		
		if (nonFundUpdate["delta"]["type"] == "deposit")
		{
			nonFund.delta.wsDeposit.emplace();
			nonFund.delta.wsDeposit->usdc = nonFundUpdate["delta"]["usdc"];
		}

		if (nonFundUpdate["delta"]["type"] == "withdraw")
		{
			nonFund.delta.wsWithdraw.emplace();
			nonFund.delta.wsWithdraw->usdc = nonFundUpdate["delta"]["usdc"];
			nonFund.delta.wsWithdraw->nonce = nonFundUpdate["delta"]["nonce"];
			nonFund.delta.wsWithdraw->fee = nonFundUpdate["delta"]["fee"];
		}

		if (nonFundUpdate["delta"]["type"] == "internalTransfer")
		{
			nonFund.delta.wsInternalTransfer.emplace();
			nonFund.delta.wsInternalTransfer->usdc = nonFundUpdate["delta"]["usdc"];
			nonFund.delta.wsInternalTransfer->user = nonFundUpdate["delta"]["user"];
			nonFund.delta.wsInternalTransfer->destination = nonFundUpdate["delta"]["destination"];
			nonFund.delta.wsInternalTransfer->fee = nonFundUpdate["delta"]["fee"];
		}

		if (nonFundUpdate["delta"]["type"] == "subAccountTransfer")
		{
			nonFund.delta.wsSubAccountTransfer.emplace();
			nonFund.delta.wsSubAccountTransfer->usdc = nonFundUpdate["delta"]["usdc"];
			nonFund.delta.wsSubAccountTransfer->user = nonFundUpdate["delta"]["user"];
			nonFund.delta.wsSubAccountTransfer->destination = nonFundUpdate["delta"]["destination"];
		}


		if (nonFundUpdate["delta"]["type"] == "liquidation")
		{
			nonFund.delta.wsLedgerLiquidation.emplace();
			nonFund.delta.wsLedgerLiquidation->accountValue = nonFundUpdate["delta"]["accountValue"];
			nonFund.delta.wsLedgerLiquidation->leverageType = nonFundUpdate["delta"]["leverageType"];

			const auto& liquidations = nonFundUpdate["delta"]["liquidatedPositions"];
			auto& positions =  nonFund.delta.wsLedgerLiquidation->liquidatedPositions;
			positions.reserve(liquidations.size());
			for (const auto& liquidation : liquidations) {
				positions.push_back({
					liquidation["coin"],
					liquidation["szi"]
				});
			}
		}


		if (nonFundUpdate["delta"]["type"] == "vaultCreate")
		{
			nonFund.delta.wsVaultDelta.emplace();
			nonFund.delta.wsVaultDelta->vault = nonFundUpdate["delta"]["vault"];
			nonFund.delta.wsVaultDelta->usdc = nonFundUpdate["delta"]["usdc"];
		}

		if (nonFundUpdate["delta"]["type"] == "vaultWithdraw")
		{
			nonFund.delta.wsVaultWithdrawal.emplace();
			nonFund.delta.wsVaultWithdrawal->vault = nonFundUpdate["delta"]["vault"];
			nonFund.delta.wsVaultWithdrawal->user = nonFundUpdate["delta"]["user"];
			nonFund.delta.wsVaultWithdrawal->requestedUsd = nonFundUpdate["delta"]["requestedUsd"];
			nonFund.delta.wsVaultWithdrawal->commission = nonFundUpdate["delta"]["commission"];
			nonFund.delta.wsVaultWithdrawal->closingCost = nonFundUpdate["delta"]["closingCost"];
			nonFund.delta.wsVaultWithdrawal->basis = nonFundUpdate["delta"]["basis"];
			nonFund.delta.wsVaultWithdrawal->netWithdrawnUsd = nonFundUpdate["delta"]["netWithdrawnUsd"];
		}

		if (nonFundUpdate["delta"]["type"] == "spotTransfer")
		{
			nonFund.delta.wsSpotTransfer.emplace();
			nonFund.delta.wsSpotTransfer->token = nonFundUpdate["delta"]["token"];
			nonFund.delta.wsSpotTransfer->amount = nonFundUpdate["delta"]["amount"];
			nonFund.delta.wsSpotTransfer->usdcValue = nonFundUpdate["delta"]["usdcValue"];
			nonFund.delta.wsSpotTransfer->user = nonFundUpdate["delta"]["user"];
			nonFund.delta.wsSpotTransfer->destination = nonFundUpdate["delta"]["destination"];
			nonFund.delta.wsSpotTransfer->fee = nonFundUpdate["delta"]["fee"];
		}

		if (nonFundUpdate["delta"]["type"] == "accountClassTransfer")
		{
			nonFund.delta.wsAccountClassTransfer.emplace();
			nonFund.delta.wsAccountClassTransfer->usdc = nonFundUpdate["delta"]["usdc"];
			nonFund.delta.wsAccountClassTransfer->toPerp = nonFundUpdate["delta"]["toPerp"];
		}

		if (nonFundUpdate["delta"]["type"] == "spotGenesis")
		{
			nonFund.delta.wsSpotGenesis.emplace();
			nonFund.delta.wsSpotGenesis->token = nonFundUpdate["delta"]["token"];
			nonFund.delta.wsSpotGenesis->amount = nonFundUpdate["delta"]["amount"];
		}

		if (nonFundUpdate["delta"]["type"] == "rewardsClaim")
		{
			nonFund.delta.wsRewardsClaim.emplace();
			nonFund.delta.wsRewardsClaim->amount = nonFundUpdate["delta"]["amount"];
		}



		if (callback_) callback_(nonFund);



	}
};

