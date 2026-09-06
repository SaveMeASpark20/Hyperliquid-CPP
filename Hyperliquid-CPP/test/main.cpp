#include "WSConnect.h"
#include <iostream>
 
#include "HyperliquidClient.h" 
#include "HyperliquidInfo.h" 

#include "WSConnect.h"

#define MODE_TEST 1 


#ifdef _WIN32
    #pragma comment(lib, "libssl.lib")
    #pragma comment(lib, "libcrypto.lib")
    #pragma comment(lib, "crypt32.lib")
    #pragma comment(lib, "ws2_32.lib")
    #pragma comment(lib, "cryptopp.lib") 
    #pragma comment(lib, "Normaliz.lib") 
    #pragma comment(lib, "Wldap32.lib") 
    #pragma comment(lib, "advapi32.lib") 
#endif

using json = nlohmann::json;

void print_hex(const std::vector<uint8_t>& vec) {
    for (uint8_t b : vec) {
        std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)b;
    }
    std::cout << std::endl;
}


int main()
{
    try
    {
        WSConnect ws;
        ws.connect();

        ws.dispatcher().userNonFundLedgerUpdatesFeed().setCallback(
            [](const WsUserNonFundingLedgerUpdate& userNonFundingUpdates)
            {
                std::cout << "========================================\n";
                std::cout << "User Non-Funding Ledger Update\n";
                std::cout << "========================================\n";

                std::cout << "Time: " << userNonFundingUpdates.time << "\n";
                std::cout << "Hash: " << userNonFundingUpdates.hash << "\n";

                if (userNonFundingUpdates.delta.wsDeposit)
                {
                    const auto& deposit =
                        *userNonFundingUpdates.delta.wsDeposit;

                    std::cout << "Type: deposit\n";
                    std::cout << "USDC: " << deposit.usdc << "\n";
                }

                if (userNonFundingUpdates.delta.wsWithdraw)
                {
                    const auto& withdraw =
                        *userNonFundingUpdates.delta.wsWithdraw;

                    std::cout << "Type: withdraw\n";
                    std::cout << "USDC: " << withdraw.usdc << "\n";
                    std::cout << "Nonce: " << withdraw.nonce << "\n";
                    std::cout << "Fee: " << withdraw.fee << "\n";
                }

                if (userNonFundingUpdates.delta.wsInternalTransfer)
                {
                    const auto& transfer =
                        *userNonFundingUpdates.delta.wsInternalTransfer;

                    std::cout << "Type: internalTransfer\n";
                    std::cout << "USDC: " << transfer.usdc << "\n";
                    std::cout << "User: " << transfer.user << "\n";
                    std::cout << "Destination: " << transfer.destination << "\n";
                    std::cout << "Fee: " << transfer.fee << "\n";
                }

                if (userNonFundingUpdates.delta.wsSubAccountTransfer)
                {
                    const auto& transfer =
                        *userNonFundingUpdates.delta.wsSubAccountTransfer;

                    std::cout << "Type: subAccountTransfer\n";
                    std::cout << "USDC: " << transfer.usdc << "\n";
                    std::cout << "User: " << transfer.user << "\n";
                    std::cout << "Destination: " << transfer.destination << "\n";
                }

                if (userNonFundingUpdates.delta.wsLedgerLiquidation)
                {
                    const auto& liquidation =
                        *userNonFundingUpdates.delta.wsLedgerLiquidation;

                    std::cout << "Type: liquidation\n";
                    std::cout << "Account Value: "
                        << liquidation.accountValue << "\n";

                    std::cout << "Leverage Type: "
                        << liquidation.leverageType << "\n";

                    std::cout << "Liquidated Positions:\n";

                    for (const auto& position : liquidation.liquidatedPositions)
                    {
                        std::cout << "  Coin: " << position.coin << "\n";
                        std::cout << "  SZI: " << position.szi << "\n";
                    }
                }

                if (userNonFundingUpdates.delta.wsVaultDelta)
                {
                    const auto& vault =
                        *userNonFundingUpdates.delta.wsVaultDelta;

                    std::cout << "Type: vaultCreate\n";
                    std::cout << "Vault: " << vault.vault << "\n";
                    std::cout << "USDC: " << vault.usdc << "\n";
                }

                if (userNonFundingUpdates.delta.wsVaultWithdrawal)
                {
                    const auto& withdrawal =
                        *userNonFundingUpdates.delta.wsVaultWithdrawal;

                    std::cout << "Type: vaultWithdraw\n";
                    std::cout << "Vault: " << withdrawal.vault << "\n";
                    std::cout << "User: " << withdrawal.user << "\n";
                    std::cout << "Requested USD: "
                        << withdrawal.requestedUsd << "\n";
                    std::cout << "Commission: "
                        << withdrawal.commission << "\n";
                    std::cout << "Closing Cost: "
                        << withdrawal.closingCost << "\n";
                    std::cout << "Basis: "
                        << withdrawal.basis << "\n";
                    std::cout << "Net Withdrawn USD: "
                        << withdrawal.netWithdrawnUsd << "\n";
                }

                if (userNonFundingUpdates.delta.wsSpotTransfer)
                {
                    const auto& transfer =
                        *userNonFundingUpdates.delta.wsSpotTransfer;

                    std::cout << "Type: spotTransfer\n";
                    std::cout << "Token: " << transfer.token << "\n";
                    std::cout << "Amount: " << transfer.amount << "\n";
                    std::cout << "USDC Value: " << transfer.usdcValue << "\n";
                    std::cout << "User: " << transfer.user << "\n";
                    std::cout << "Destination: " << transfer.destination << "\n";
                    std::cout << "Fee: " << transfer.fee << "\n";
                }

                if (userNonFundingUpdates.delta.wsAccountClassTransfer)
                {
                    const auto& transfer =
                        *userNonFundingUpdates.delta.wsAccountClassTransfer;

                    std::cout << "Type: accountClassTransfer\n";
                    std::cout << "USDC: " << transfer.usdc << "\n";
                    std::cout << "To Perp: "
                        << transfer.toPerp << "\n";
                }

                if (userNonFundingUpdates.delta.wsSpotGenesis)
                {
                    const auto& genesis =
                        *userNonFundingUpdates.delta.wsSpotGenesis;

                    std::cout << "Type: spotGenesis\n";
                    std::cout << "Token: " << genesis.token << "\n";
                    std::cout << "Amount: " << genesis.amount << "\n";
                }

                if (userNonFundingUpdates.delta.wsRewardsClaim)
                {
                    const auto& rewards =
                        *userNonFundingUpdates.delta.wsRewardsClaim;

                    std::cout << "Type: rewardsClaim\n";
                    std::cout << "Amount: " << rewards.amount << "\n";
                }

                std::cout << "========================================\n";
            }
        );

        ws.subscribeUserNonFundLedgerUpdates(
            "0x7fdafde5cfb5465924316eced2d3715494c517d1"
        );


        //ws.dispatcher().activeAssetDataFeed().setCallback(
        //    [](const WsActiveAssetData& activeAssetData)
        //    {
        //        std::cout << "user: " << activeAssetData.user << "\n";
        //        std::cout << "coin: " << activeAssetData.coin << "\n";
        //        std::cout << "leverage type: " << activeAssetData.leverage.type << "\n";
        //        std::cout << "leverage value: " << activeAssetData.leverage.value << "\n";
        //        std::cout << "maxTradeSzs: " << activeAssetData.maxTradeSzs[0] << "\n";
        //        std::cout << "maxTradeSzs: " << activeAssetData.maxTradeSzs[1] << "\n";
        //        std::cout << "availableToTrade: " << activeAssetData.availableToTrade[0] << "\n";
        //        std::cout << "availableToTrade: " << activeAssetData.availableToTrade[1] << "\n";
        //    }
        //);
        // ws.subscribeActiveAssetData("BTC", "0x7fdafde5cfb5465924316eced2d3715494c517d1");


        //ws.dispatcher().activeAssetCtxFeed().setCallback(
        //    [](const WsActiveAssetsSpotOrPerp& asset)
        //    {
        //        std::cout << "what is happening?";
        //        if (asset.spotAsset)
        //        {
        //            std::cout << "Spot coin: " << asset.spotAsset->coin << "\n";
        //            std::cout << "Spot circulatingSupply: " << asset.spotAsset->ctx.circulatingSupply << "\n";
        //            std::cout << "Spot dayNtlVlm: " << asset.spotAsset->ctx.dayNtlVlm << "\n";
        //            std::cout << "Spot prevDayPx: " << asset.spotAsset->ctx.prevDayPx << "\n";
        //            std::cout << "Spot markPx: " << asset.spotAsset->ctx.markPx << "\n";
        //            if (asset.spotAsset->ctx.midPx) {
        //                std::cout << "Spot midPx: " << *asset.spotAsset->ctx.midPx << "\n";
        //            }
        //        }

        //        if (asset.perpAsset)
        //        {
        //            std::cout << "Perp coin: " << asset.perpAsset->coin << "\n";
        //            std::cout << "Perp dayNtlVlm: " << asset.perpAsset->ctx.dayNtlVlm << "\n";
        //            std::cout << "Perp prevDayPx: " << asset.perpAsset->ctx.prevDayPx << "\n";
        //            std::cout << "Perp markPx: " << asset.perpAsset->ctx.markPx << "\n";

        //            if (asset.perpAsset->ctx.midPx) {
        //                std::cout << "Spot midPx: " << *asset.perpAsset->ctx.midPx << "\n";
        //            }
        //            std::cout << "Perp funding: " << asset.perpAsset->ctx.funding << "\n";
        //            std::cout << "Perp openInterest: " << asset.perpAsset->ctx.openInterest << "\n";
        //            std::cout << "Perp oraclePx: " << asset.perpAsset->ctx.oraclePx << "\n";
        //        }
        //    }
        //);
        //ws.subscribeActiveAssetCtx("@1");

        //ws.dispatcher().userFundingFeed().setCallback(
        //    [](const WsUserFunding& userFunding)
        //    {
        //        std::cout << "Time:" << userFunding.time << "\n";
        //        std::cout << "Coin:" << userFunding.coin << "\n";
        //        std::cout << "USDC:" << userFunding.usdc << "\n";
        //        std::cout << "SZI:" << userFunding.szi << "\n";
        //        std::cout << "fundingRate:" << userFunding.fundingRate << "\n";
        //    }
        //);
        // ws.subscribeUserFunding("0x7fdafde5cfb5465924316eced2d3715494c517d1");

        //ws.dispatcher().orderUpdateFeed().setCallback(
        //    [](const OrderUpdate& orderUpd)
        //    {
        //        std::cout << "candle received!" << "\n";
        //        std::cout << "Coin : " << orderUpd.order.coin << "\n";
        //        std::cout << "Side : " << orderUpd.order.side << "\n";
        //        std::cout << "limitPx : " << orderUpd.order.limitPx << "\n";
        //        std::cout << "sz : " << orderUpd.order.sz << "\n";
        //        std::cout << "oid : " << orderUpd.order.oid << "\n";
        //        std::cout << "timestamp : " << orderUpd.order.timestamp << "\n";
        //        std::cout << "orig size : " << orderUpd.order.origSz << "\n";
        //        if (orderUpd.order.cloid)
        //        {
        //            std::cout << "cloid : " << *orderUpd.order.cloid;
        //        }
        //        std::cout << "status: " << orderUpd.status << "\n";
        //        std::cout << "statusTimestamp : " << orderUpd.status << "\n";
        //    }
        //);
        //ws.subscribeOrderUpdate("0x7fdafde5cfb5465924316eced2d3715494c517d1");

        //ws.dispatcher().candleFeed().setCallback(
        //    [](const Candle& candle)
        //    {
        //        std::cout << "candle received!" << "\n";
        //        std::cout << "Open millis : " << candle.t << "\n";
        //        std::cout << "Close millis : " << candle.T << "\n";
        //        std::cout << "coin : " << candle.s << "\n";
        //        std::cout << "interval : " << candle.i << "\n";
        //        std::cout << "open price : " << candle.o << "\n";
        //        std::cout << "close price : " << candle.c << "\n";
        //        std::cout << "high price : " << candle.h << "\n";
        //        std::cout << "low price : " << candle.l << "\n";
        //        std::cout << "volume : " << candle.v << "\n";
        //        std::cout << "number of trades :" << candle.n << "\n";
        //    }
        //);
        // ws.subscribeCandle("BTC","1m");

        //ws.dispatcher().userFillsFeed().setCallback(
        //    [](const WsUserFills& userFills)
        //    {
        //        std::cout << "User fills received!" << "\n";

        //        std::cout << "user" << userFills.user << "\n";
        //        if (userFills.isSnapshot)
        //            std::cout << "isSnapshot: "
        //            << *userFills.isSnapshot
        //            << "\n";
        //        for (const auto& fill : userFills.fills)
        //        {
        //            std::cout << "coin: " << fill.coin << "\n";
        //            std::cout << "px: " << fill.px << "\n";
        //            std::cout << "side: " << fill.side << "\n";
        //            std::cout << "startPosition: " << fill.startPosition << "\n";
        //            std::cout << "dir: " << fill.dir << "\n";
        //            std::cout << "closedPnl: " << fill.closedPnl << "\n";
        //            std::cout << "oid: " << fill.oid << "\n";
        //            std::cout << "tid: " << fill.tid << "\n";
        //        }


        //    }
        //);
        //    ws.subscribeUserFills("0x7fdafde5cfb5465924316eced2d3715494c517d1");
        // 
        // 
        //ws.dispatcher().userEventFeed().setCallback(
        //    [](const WsUserEvent& userEvent)
        //    {
        //        std::cout << "User event received!\n";

        //        for (const auto& fill : userEvent.fills)
        //        {
        //            std::cout << "coin: " << fill.coin << "\n";
        //            std::cout << "px: " << fill.px << "\n";
        //            std::cout << "side: " << fill.side << "\n";
        //            std::cout << "startPosition: " << fill.startPosition << "\n";
        //            std::cout << "dir: " << fill.dir << "\n";
        //            std::cout << "closedPnl: " << fill.closedPnl << "\n";
        //            std::cout << "oid: " << fill.oid << "\n";
        //            std::cout << "tid: " << fill.tid << "\n";
        //        }

        //        if (userEvent.funding)
        //        {
        //            std::cout << "Funding:\n";
        //            std::cout << "coin: " << userEvent.funding->coin << "\n";
        //            std::cout << "time: " << userEvent.funding->time << "\n";
        //            std::cout << "usdc: " << userEvent.funding->usdc << "\n";
        //        }

        //        if (userEvent.liquidation)
        //        {
        //            std::cout << "Liquidation:\n";
        //            std::cout << "lid: " << userEvent.liquidation->lid << "\n";
        //        }
        //    }
        //);

        //ws.subscribeUserEvent("0x7fdafde5cfb5465924316eced2d3715494c517d1");


        //ws.dispatcher().tradeFeed().setCallback(
        //    [](const Trade& trade)
        //    {
                //std::cout
                //    << trade.coin
                //    << " "
                //    << trade.px
                //    << " "
                //    << trade.sz
                //    << "\n";
            //});

        //ws.subscribeTrades("BTC");

        //ws.dispatcher().bboFeed().setCallback(
        //    [](const WsBbo& bbo)
        //    {
            //    std::cout
            //        << bbo.coin
            //        << " "
            //        << bbo.time
            //        << " "
            //        << "\n"; 
            //        if (bbo.bbo1)
            //        {
            //            std::cout << bbo.bbo1->px
            //                << " "
            //                << bbo.bbo1->sz
            //                << " "
            //                << bbo.bbo1->n
            //                << "\n";
            //        }

            //        if (bbo.bbo2)
            //        {
            //            std::cout << bbo.bbo2->px
            //            << " "
            //            << bbo.bbo2->sz
            //            << " "
            //            << bbo.bbo2->n
            //            << "\n";
            //        }
            //});

        //ws.subscribeBBO("BTC");

        //ws.dispatcher().l2BookFeed().setCallback(
        //    [](const WsBook& l2Book)
        //    {
        //        //std::cout << l2Book.coin << "\n";
        //        for (const auto& level : l2Book.bids)
        //        {
        //            std::cout
        //                << "bids: " << "\n"
        //                << level.px << " "
        //                << level.sz << " "
        //                << level.n << "\n";
        //        }

        //        for (const auto& level : l2Book.asks)
        //        {
        //            std::cout
        //                << "asks: " << "\n"
        //                << level.px << " "
        //                << level.sz << " "
        //                << level.n << "\n";
        //        }
        //    });

        //ws.subscribeL2Book("BTC");
    }
    catch (const std::exception& ex)
    {
        std::cerr
            << "ERROR: "
            << ex.what()
            << std::endl;
    }

    return 0;
}