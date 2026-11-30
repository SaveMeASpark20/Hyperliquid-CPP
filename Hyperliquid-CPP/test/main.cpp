#include "WSConnect.h"
#include <iostream>
 
#include "HyperliquidClient.h" 
#include "HyperliquidTypes.h" 
#include "HyperliquidInfo.h" 
#include "HyperliquidConfig.h"
#include <simdjson.h>
#include "AllMids.h"
#include <filesystem>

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

//using json = nlohmann::json;
//
//void print_hex(const std::vector<uint8_t>& vec) {
//    for (uint8_t b : vec) {
//        std::cout << std::setw(2) << std::setfill('0') << std::hex << (int)b;
//    }
//    std::cout << std::endl;
//}

struct BboQuote
{
    double bid = 0.0;
    double ask = 0.0;

    double bidSize = 0.0;
    double askSize = 0.0;

    long long time = 0;

    std::chrono::steady_clock::time_point receivedAt{};

    bool valid = false;
};

struct SharedBbo
{
    BboQuote btcPerp;
    BboQuote btcSpot;

    std::mutex mutex;

    uint64_t perpCounter = 0;
    uint64_t spotCounter = 0;
};

struct TradingCosts
{
    // Rates expressed in basis points (bps).
    double spotFeeBps = 1.0;
    double perpFeeBps = 1.0;

    // Estimated slippage per leg, in bps.
    double spotSlippageBps = 0.5;
    double perpSlippageBps = 0.5;

    // Estimated funding cost for the holding period, in bps.
    // Positive = cost; negative = credit.
    double fundingCostBps = 2.0;
};

struct TradeEstimate
{
    double grossBps = 0.0;
    double totalCostBps = 0.0;
    double netBps = 0.0;
    double notionalUsd = 0.0;
    double estimatedNetUsd = 0.0;
};


//struct PaperTrade
//{
//    bool open = false;
//
//    double spotEntry = 0.0;
//    double perpEntry = 0.0;
//    double btcQuantity = 0.0;
//
//    double entryBasisBps = 0.0;
//    double entryFeesUsd = 0.0;
//    double fundingReceivedUsd = 0.0;
//
//    // Mid-price basis when the trade was entered.
//    double entryMidBasisBps = 0.0;
//};

TradeEstimate calculateNetBasis(
    double grossBps,
    double notionalUsd,
    const TradingCosts& costs)
{
    TradeEstimate result;

    result.grossBps = grossBps;

    result.totalCostBps =
        costs.spotFeeBps +
        costs.perpFeeBps +
        costs.spotSlippageBps +
        costs.perpSlippageBps +
        costs.fundingCostBps;

    result.netBps =
        result.grossBps - result.totalCostBps;

    result.notionalUsd = notionalUsd;

    result.estimatedNetUsd =
        notionalUsd * result.netBps / 10000.0;

    return result;
};

//double calculatePaperPnl(
//    const PaperTrade& trade,
//    const BboQuote& spot,
//    const BboQuote& perp,
//    double estimatedExitFeesUsd)
//{
//    const double spotPnl =
//        trade.btcQuantity *
//        (spot.bid - trade.spotEntry);
//
//    const double perpPnl =
//        trade.btcQuantity *
//        (trade.perpEntry - perp.ask);
//
//    return spotPnl
//        + perpPnl
//        + trade.fundingReceivedUsd
//        - trade.entryFeesUsd
//        - estimatedExitFeesUsd;
//}::cout






int main()
{
    try {
    const HpConfig config = HyperliquidConfigLoader::load("config.json");


    std::cout << "Is Mainnet: " << config.isMainnet << " API Host: " << config.apiHost << " WS Host: " << config.wsHost << " PORT: " << config.apiPort << " WALLET ADDRESS: " << config.walletAddress << "\n";

    //HyperliquidInfo info(config);

    //std::string userfills = info.infoRequest("userFills", json::object({
    //{"user", "0xeD0Bb03089Ae4ff5A97C84642F17654bbf839cC9"}
    //    }));
    //
    //std::cout << userfills;

    //HyperliquidSigner signer(config);

    //// Initialize HTTP and WebSocket clients
    //HttpClient httpClient(config);
    //WSConnect ws(config);

    //HyperliquidClient client(config);
    //OrderWire order;

    //order.asset = 0;
    //order.is_buy = true;
    //order.px = "69.685";
    //order.sz = "0";
    //order.reduce_only = false;
    //order.tif = "Ioc";


    //client.placeOrder(order);

    //std::cout << "Working directory: "
    //    << std::filesystem::current_path()
    //    << '\n';
    //try
    //{
        //std::cout << "Starting Hyperliquid SIMDJSON testing target..." << "\n";

        //SharedMarketData marketData;
        //
        //std::string mockAllMidsPayload = R"({
        //"channel": "allMids",
        //"data": {
        //    "mids": {
        //        "BTC": "94250.75",
        //        "ETH": "2645.20",
        //        "SOL": "184.65",
        //        "TIA": "5.123"
        //    }
        //}
        //})";
        //
        //AllMidsParser::processPayload(mockAllMidsPayload, marketData);

        //marketData.printSnapshot();

        //double currentEthPrice = marketData.getPrice("ETH");

        //std::cout << "Verified standalone safe Read (ETH): $" << currentEthPrice << "\n";

        //std::cout << "Starting Industrial Architecture C++ Engine Layout... \n";

        //SharedMarketData globalMarketState; 

        //
        //if (!globalMarketState.bootstrapExchangeMetadata(globalMarketState, "meta"))
        //{
        //    std::cerr << "Initialization aborted due to metadata configuration mapping failures. \n";
        //    return -1;
        //}
        //if (!globalMarketState.bootstrapExchangeMetadata(globalMarketState, "spotMeta"))
        //{
        //    std::cerr << "Initialization aborted due to metadata configuration mapping failures. \n";
        //    return -1;
        //}
        //HyperliquidWSListener wsClient(globalMarketState);

        //std::thread diagnosticMonitor([&globalMarketState]() {
        //    while (true) {
        //        std::this_thread::sleep_for(std::chrono::seconds(5));
        //        globalMarketState.printSnapshot();
        //    }
        //});

        //diagnosticMonitor.detach();

        //wsClient.startStreamLoop();

        //return 0;
        

        WSConnect ws(config);
        ws.connect();

        //SharedBbo sharedBbo;

        //ws.dispatcher().bboFeed().setCallback(
        //    [&sharedBbo](const WsBbo& bbo)
        //    {
        //        if (!bbo.bbo1 || !bbo.bbo2)
        //            return;

        //        BboQuote quote;

        //        // Assuming bbo1 = bid and bbo2 = ask.
        //        quote.bid = std::stod(bbo.bbo1->px);
        //        quote.bidSize = std::stod(bbo.bbo1->sz);

        //        quote.ask = std::stod(bbo.bbo2->px);
        //        quote.askSize = std::stod(bbo.bbo2->sz);

        //        quote.time = bbo.time;
        //        quote.valid =
        //            std::isfinite(quote.bid) &&
        //            std::isfinite(quote.ask) &&
        //            quote.bid > 0.0 &&
        //            quote.ask >= quote.bid;

        //        if (!quote.valid)
        //            return;

        //        quote.receivedAt = std::chrono::steady_clock::now();

        //        // Update the quote for the instrument that sent this callback.
        //        std::lock_guard<std::mutex> lock(sharedBbo.mutex);

        //        //std::atomic<int> spotCounter{ 0 };
        //        //std::atomic<int> perpCounter{ 0 };


        //        if (bbo.coin == "BTC")
        //        {
        //            sharedBbo.btcPerp = quote;
        //            ++sharedBbo.perpCounter;
        //        }
        //        else if (bbo.coin == "@142")
        //        {
        //            sharedBbo.btcSpot = quote;
        //            ++sharedBbo.spotCounter;
        //        }
        //        else
        //        {
        //            return;
        //        }

        //        const BboQuote& perp = sharedBbo.btcPerp;
        //        const BboQuote& spot = sharedBbo.btcSpot;

        //        // Your existing BBO calculations.
        //        double midPrice = (quote.bid + quote.ask) / 2.0;
        //        double spread = quote.ask - quote.bid;
        //        double totalSize = quote.bidSize + quote.askSize;

        //        double imbalance = 0.0;

        //        if (totalSize > 0.0)
        //        {
        //            imbalance =
        //                (quote.bidSize - quote.askSize) / totalSize;
        //        }

        //        std::cout
        //            << "\n Coin: " << bbo.coin
        //            << " | Mid: " << midPrice
        //            << " | Bid: " << quote.bid
        //            << " | Ask: " << quote.ask
        //            << " | Spread: " << spread
        //            << " | Imbalance: " << imbalance
        //            << "\n";
        //        std::cout
        //            << "\n SpotCounter:  " << sharedBbo.spotCounter
        //            << " | PerpCounter: " << sharedBbo.perpCounter
        //            << "\n";

        //        if (imbalance > 0.5)
        //            std::cout << "BUY PRESSURE\n";
        //        else if (imbalance < -0.5)
        //            std::cout << "SELL PRESSURE\n";
        //        else
        //            std::cout << "BALANCED\n";

        //        // We cannot calculate the basis until both quotes exist.
        //        if (!perp.valid || !spot.valid)
        //        {
        //            std::cout << "Waiting for both spot and perp quotes...\n";
        //            return;
        //        }

        //        // Reject quotes that are too far apart in time.
        //        // This assumes bbo.time is in milliseconds.
        //        constexpr long long MAX_QUOTE_AGE_MS = 250;
        //        constexpr long long MAX_TIMESTAMP_DIFF_MS = 250;

        //        const auto now = std::chrono::steady_clock::now();

        //        const auto perpAge = std::chrono::duration_cast<std::chrono::milliseconds>(now - perp.receivedAt).count();

        //        const auto spotAge = std::chrono::duration_cast<std::chrono::milliseconds>(now - spot.receivedAt).count();

        //        long long timeDifference = std::llabs(perp.time - spot.time);

        //        if (perpAge > MAX_QUOTE_AGE_MS || spotAge > MAX_QUOTE_AGE_MS)
        //        {
        //            std::cout << "At least one quote is stale. "
        //                << "Perp age: " << perpAge
        //                << "ms, Spot age: " << spotAge
        //                << "ms \n";
        //            return;
        //        }

        //        if (timeDifference > MAX_TIMESTAMP_DIFF_MS)
        //        {
        //            std::cout << "Quote timestamps differ by "
        //                << timeDifference << "ms \n";
        //            return;
        //        }
        //        // Direction A:
        //        // Buy spot at the ask; sell perp at the bid.
        //        double buySpotSellPerp =
        //            (perp.bid - spot.ask) / spot.ask * 10000.0;

        //        // Direction B:
        //        // Buy perp at the ask; sell spot at the bid.
        //        double buyPerpSellSpot =
        //            (spot.bid - perp.ask) / perp.ask * 10000.0;


        //        TradingCosts costs;

        //        // Example values only — replace with your actual costs.
        //        costs.spotFeeBps = 4.0;
        //        costs.perpFeeBps = 6.0;
        //        costs.spotSlippageBps = 0.5;
        //        costs.perpSlippageBps = 0.5;
        //        costs.fundingCostBps = -1.3;

        //        const double notionalUsd = 10;

        //        TradeEstimate directionA = calculateNetBasis(
        //            buySpotSellPerp,
        //            notionalUsd,
        //            costs);

        //        TradeEstimate directionB = calculateNetBasis(
        //            buyPerpSellSpot,
        //            notionalUsd,
        //            costs);

        //        std::cout
        //            << "\n========== NET BASIS ==========\n"
        //            << "Buy spot / sell perp: "
        //            << directionA.netBps << " bps"
        //            << " | Estimated net: $"
        //            << directionA.estimatedNetUsd << '\n'
        //            << "Buy perp / sell spot: "
        //            << directionB.netBps << " bps"
        //            << " | Estimated net: $"
        //            << directionB.estimatedNetUsd << '\n';


        //        std::cout
        //            << "\n========== SPOT / PERP BASIS ==========\n"
        //            << "Spot bid: " << spot.bid
        //            << " | Spot ask: " << spot.ask << '\n'
        //            << "Perp bid: " << perp.bid
        //            << " | Perp ask: " << perp.ask << '\n'
        //            << "Buy spot / sell perp: "
        //            << buySpotSellPerp << " bps\n"
        //            << "Buy perp / sell spot: "
        //            << buyPerpSellSpot << " bps\n";
        //    });

        //SharedBbo sharedBbo;
        //PaperTrade trade;

        //// --------------------------------------------------------
        //// PAPER-TRADING SETTINGS
        //// --------------------------------------------------------

        //constexpr double NOTIONAL_USD = 10.0;

        //// Illustrative targets, NOT validated trading parameters.
        //constexpr double TAKE_PROFIT_USD = 0.01;
        //constexpr double MAX_LOSS_USD = 0.02;

        //// Stop if the mid-price basis widens this much.
        //constexpr double MAX_BASIS_WIDENING_BPS = 5.0;

        //// Based on the fees you previously supplied:
        ////
        //// Spot: $0.004 per $10 execution = 4 bps
        //// Perp: $0.0015 per $10 execution = 1.5 bps
        ////
        //// These are assumed fee rates, not verified account fees.
        //constexpr double SPOT_FEE_BPS = 4.0;
        //constexpr double PERP_FEE_BPS = 1.5;

        //// Additional allowance for slippage across the round trip.
        //// Calibrate using recorded order-book data.
        //constexpr double ROUND_TRIP_SLIPPAGE_BPS = 2.0;

        //// Entry filter: estimated round-trip fees + slippage.
        //constexpr double MIN_ENTRY_EDGE_BPS =
        //2.0 * (SPOT_FEE_BPS + PERP_FEE_BPS)
        //+ ROUND_TRIP_SLIPPAGE_BPS;

        //constexpr long long MAX_QUOTE_AGE_MS = 250;
        //constexpr long long MAX_TIMESTAMP_DIFF_MS = 250;

        //// --------------------------------------------------------
        //// REGISTER THE BBO CALLBACK
        //// --------------------------------------------------------

        //ws.dispatcher().bboFeed().setCallback(
        //    [&sharedBbo, &trade](
        //        const WsBbo& bbo)
        //    {
        //        // Require both sides of the BBO.
        //        if (!bbo.bbo1 || !bbo.bbo2)
        //            return;

        //        BboQuote quote;

        //        try
        //        {
        //            // Assumes bbo1 = bid and bbo2 = ask,
        //            // matching your existing SDK usage.
        //            quote.bid = std::stod(bbo.bbo1->px);
        //            quote.bidSize = std::stod(bbo.bbo1->sz);

        //            quote.ask = std::stod(bbo.bbo2->px);
        //            quote.askSize = std::stod(bbo.bbo2->sz);
        //        }
        //        catch (const std::exception&)
        //        {
        //            return;
        //        }

        //        quote.time = bbo.time;
        //        quote.receivedAt =
        //            std::chrono::steady_clock::now();

        //        quote.valid =
        //            std::isfinite(quote.bid) &&
        //            std::isfinite(quote.ask) &&
        //            std::isfinite(quote.bidSize) &&
        //            std::isfinite(quote.askSize) &&
        //            quote.bid > 0.0 &&
        //            quote.ask >= quote.bid &&
        //            quote.bidSize >= 0.0 &&
        //            quote.askSize >= 0.0;

        //        if (!quote.valid)
        //            return;

        //        BboQuote spot;
        //        BboQuote perp;

        //        // Update shared data and copy it while locked.
        //        {
        //            std::lock_guard<std::mutex> lock(
        //                sharedBbo.mutex);

        //            if (bbo.coin == "BTC")
        //            {
        //                sharedBbo.btcPerp = quote;
        //                ++sharedBbo.perpCounter;
        //            }
        //            else if (bbo.coin == "@142")
        //            {
        //                sharedBbo.btcSpot = quote;
        //                ++sharedBbo.spotCounter;
        //            }
        //            else
        //            {
        //                return;
        //            }

        //            spot = sharedBbo.btcSpot;
        //            perp = sharedBbo.btcPerp;
        //        }

        //        // The mutex is released here.
        //        // Do calculations and printing outside the lock.

        //        if (!spot.valid || !perp.valid)
        //            return;

        //        const auto now =
        //            std::chrono::steady_clock::now();

        //        const auto spotAge =
        //            std::chrono::duration_cast<
        //            std::chrono::milliseconds>(
        //                now - spot.receivedAt).count();

        //        const auto perpAge =
        //            std::chrono::duration_cast<
        //            std::chrono::milliseconds>(
        //                now - perp.receivedAt).count();

        //        if (spotAge > MAX_QUOTE_AGE_MS ||
        //            perpAge > MAX_QUOTE_AGE_MS)
        //        {
        //            std::cout
        //                << "Skipping stale quotes. Spot age: "
        //                << spotAge
        //                << " ms, perp age: "
        //                << perpAge << " ms\n";

        //            return;
        //        }

        //        // Assumes both exchange timestamps use milliseconds.
        //        if (std::llabs(spot.time - perp.time) >
        //            MAX_TIMESTAMP_DIFF_MS)
        //        {
        //            std::cout
        //                << "Skipping quotes with mismatched "
        //                << "timestamps.\n";

        //            return;
        //        }

        //        // ------------------------------------------------
        //        // CALCULATE BASIS
        //        // ------------------------------------------------

        //        const double spotMid =
        //            (spot.bid + spot.ask) / 2.0;

        //        const double perpMid =
        //            (perp.bid + perp.ask) / 2.0;

        //        // Mid-price basis is useful for tracking changes.
        //        const double midBasisBps =
        //            (perpMid - spotMid)
        //            / spotMid * 10000.0;

        //        // Executable entry: buy spot at ask, short perp at bid.
        //        const double entryEdgeBps =
        //            (perp.bid - spot.ask)
        //            / spot.ask * 10000.0;

        //        // Executable exit: sell spot at bid, buy perp at ask.
        //        const double exitEdgeBps =
        //            (perp.ask - spot.bid)
        //            / spot.bid * 10000.0;

        //        std::cout
        //            << "\n================================\n"
        //            << "BTC SPOT / PERP MONITOR\n"
        //            << "Spot bid: " << spot.bid
        //            << " | ask: " << spot.ask << '\n'
        //            << "Perp bid: " << perp.bid
        //            << " | ask: " << perp.ask << '\n'
        //            << "Mid basis: " << midBasisBps << " bps\n"
        //            << "Executable entry edge: "
        //            << entryEdgeBps << " bps\n"
        //            << "Executable exit edge: "
        //            << exitEdgeBps << " bps\n"
        //            << "Spot updates: "
        //            << sharedBbo.spotCounter
        //            << " | Perp updates: "
        //            << sharedBbo.perpCounter << '\n';

        //        // ------------------------------------------------
        //        // PAPER ENTRY
        //        // ------------------------------------------------

        //        if (!trade.open)
        //        {
        //            std::cout
        //                << "Required entry edge: "
        //                << MIN_ENTRY_EDGE_BPS
        //                << " bps\n";

        //            if (entryEdgeBps <= MIN_ENTRY_EDGE_BPS)
        //            {
        //                std::cout
        //                    << "NO ENTRY: edge does not "
        //                    << "exceed modeled costs.\n";

        //                return;
        //            }

        //            // Use the spot notional to set the BTC quantity.
        //            // Both legs have the same BTC quantity.
        //            trade.btcQuantity =
        //                NOTIONAL_USD / spot.ask;

        //            // Store executable entry prices.
        //            trade.spotEntry = spot.ask;
        //            trade.perpEntry = perp.bid;

        //            trade.entryMidBasisBps = midBasisBps;

        //            // Entry fees for both legs.
        //            const double spotEntryNotional =
        //                trade.btcQuantity * spot.ask;

        //            const double perpEntryNotional =
        //                trade.btcQuantity * perp.bid;

        //            trade.entryFeesUsd =
        //                spotEntryNotional *
        //                SPOT_FEE_BPS / 10000.0
        //                +
        //                perpEntryNotional *
        //                PERP_FEE_BPS / 10000.0;

        //            // Funding must be updated from actual funding data.
        //            trade.fundingReceivedUsd = 0.0;

        //            trade.open = true;

        //            std::cout
        //                << "\nPAPER ENTRY: BUY SPOT / SHORT PERP\n"
        //                << "Spot entry: " << trade.spotEntry << '\n'
        //                << "Perp entry: " << trade.perpEntry << '\n'
        //                << "BTC quantity per leg: "
        //                << trade.btcQuantity << '\n'
        //                << "Modeled entry fees: $"
        //                << trade.entryFeesUsd << '\n';

        //            return;
        //        }

        //        // ------------------------------------------------
        //        // MONITOR AN OPEN PAPER TRADE
        //        // ------------------------------------------------

        //        const double spotExitNotional =
        //            trade.btcQuantity * spot.bid;

        //        const double perpExitNotional =
        //            trade.btcQuantity * perp.ask;

        //        const double estimatedExitFeesUsd =
        //            spotExitNotional *
        //            SPOT_FEE_BPS / 10000.0
        //            +
        //            perpExitNotional *
        //            PERP_FEE_BPS / 10000.0;

        //        const double netPnl = calculatePaperPnl(
        //            trade,
        //            spot,
        //            perp,
        //            estimatedExitFeesUsd);

        //        // Compare mid basis with mid basis.
        //        const double basisWideningBps =
        //            midBasisBps - trade.entryMidBasisBps;

        //        std::cout
        //            << "\nPAPER TRADE OPEN\n"
        //            << "Estimated net PnL: $"
        //            << netPnl << '\n'
        //            << "Funding recorded: $"
        //            << trade.fundingReceivedUsd << '\n'
        //            << "Basis change: "
        //            << basisWideningBps << " bps\n";

        //        // ------------------------------------------------
        //        // EXIT DECISION
        //        // ------------------------------------------------

        //        const char* exitReason = nullptr;

        //        if (netPnl >= TAKE_PROFIT_USD)
        //        {
        //            exitReason = "TAKE PROFIT";
        //        }
        //        else if (netPnl <= -MAX_LOSS_USD)
        //        {
        //            exitReason = "STOP LOSS";
        //        }
        //        else if (
        //            basisWideningBps >=
        //            MAX_BASIS_WIDENING_BPS)
        //        {
        //            exitReason = "BASIS RISK LIMIT";
        //        }

        //        if (exitReason != nullptr)
        //        {
        //            std::cout
        //                << "\nPAPER EXIT SIGNAL: "
        //                << exitReason << '\n'
        //                << "Estimated net PnL: $"
        //                << netPnl << '\n';

        //            // This only closes the simulated trade.
        //            // No exchange orders are sent.
        //            trade.open = false;
        //        }
        //        else
        //        {
        //            std::cout
        //                << "ACTION: KEEP MONITORING\n";
        //        }
        //    });

        // --------------------------------------------------------
        // SUBSCRIBE TO BOTH MARKETS
        // --------------------------------------------------------


        //ws.subscribeBBO("BTC");
        //ws.subscribeBBO("@142");
        //ws.run();


        //ws.dispatcher().l2BookFeed().setCallback(
        //    [](const WsBook& l2Book)
        //    {
        //        std::cout << "l2Book : " << "\n";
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


        //ws.dispatcher().tradeFeed().setCallback(
        //    [](const Trade& trade)
        //    {
        //        std::cout
        //            << "Trade: "
        //            << trade.coin
        //            << " "
        //            << trade.px
        //            << " "
        //            << trade.sz
        //            << "\n";
        //    });
        ////ws.subscribeL2Book("BTC");
        //ws.subscribeTrades("@142");
        //ws.run();
        //
        //ws.dispatcher().userNonFundLedgerUpdatesFeed().setCallback(
        //    [](const WsUserNonFundingLedgerUpdate& userNonFundingUpdates)
        //    {
        //        std::cout << "========================================\n";
        //        std::cout << "User Non-Funding Ledger Update\n";
        //        std::cout << "========================================\n";

        //        std::cout << "Time: " << userNonFundingUpdates.time << "\n";
        //        std::cout << "Hash: " << userNonFundingUpdates.hash << "\n";

        //        if (userNonFundingUpdates.delta.wsDeposit)
        //        {
        //            const auto& deposit =
        //                *userNonFundingUpdates.delta.wsDeposit;

        //            std::cout << "Type: deposit\n";
        //            std::cout << "USDC: " << deposit.usdc << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsWithdraw)
        //        {
        //            const auto& withdraw =
        //                *userNonFundingUpdates.delta.wsWithdraw;

        //            std::cout << "Type: withdraw\n";
        //            std::cout << "USDC: " << withdraw.usdc << "\n";
        //            std::cout << "Nonce: " << withdraw.nonce << "\n";
        //            std::cout << "Fee: " << withdraw.fee << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsInternalTransfer)
        //        {
        //            const auto& transfer =
        //                *userNonFundingUpdates.delta.wsInternalTransfer;

        //            std::cout << "Type: internalTransfer\n";
        //            std::cout << "USDC: " << transfer.usdc << "\n";
        //            std::cout << "User: " << transfer.user << "\n";
        //            std::cout << "Destination: " << transfer.destination << "\n";
        //            std::cout << "Fee: " << transfer.fee << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsSubAccountTransfer)
        //        {
        //            const auto& transfer =
        //                *userNonFundingUpdates.delta.wsSubAccountTransfer;

        //            std::cout << "Type: subAccountTransfer\n";
        //            std::cout << "USDC: " << transfer.usdc << "\n";
        //            std::cout << "User: " << transfer.user << "\n";
        //            std::cout << "Destination: " << transfer.destination << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsLedgerLiquidation)
        //        {
        //            const auto& liquidation =
        //                *userNonFundingUpdates.delta.wsLedgerLiquidation;

        //            std::cout << "Type: liquidation\n";
        //            std::cout << "Account Value: "
        //                << liquidation.accountValue << "\n";

        //            std::cout << "Leverage Type: "
        //                << liquidation.leverageType << "\n";

        //            std::cout << "Liquidated Positions:\n";

        //            for (const auto& position : liquidation.liquidatedPositions)
        //            {
        //                std::cout << "  Coin: " << position.coin << "\n";
        //                std::cout << "  SZI: " << position.szi << "\n";
        //            }
        //        }

        //        if (userNonFundingUpdates.delta.wsVaultDelta)
        //        {
        //            const auto& vault =
        //                *userNonFundingUpdates.delta.wsVaultDelta;

        //            std::cout << "Type: vaultCreate\n";
        //            std::cout << "Vault: " << vault.vault << "\n";
        //            std::cout << "USDC: " << vault.usdc << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsVaultWithdrawal)
        //        {
        //            const auto& withdrawal =
        //                *userNonFundingUpdates.delta.wsVaultWithdrawal;

        //            std::cout << "Type: vaultWithdraw\n";
        //            std::cout << "Vault: " << withdrawal.vault << "\n";
        //            std::cout << "User: " << withdrawal.user << "\n";
        //            std::cout << "Requested USD: "
        //                << withdrawal.requestedUsd << "\n";
        //            std::cout << "Commission: "
        //                << withdrawal.commission << "\n";
        //            std::cout << "Closing Cost: "
        //                << withdrawal.closingCost << "\n";
        //            std::cout << "Basis: "
        //                << withdrawal.basis << "\n";
        //            std::cout << "Net Withdrawn USD: "
        //                << withdrawal.netWithdrawnUsd << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsSpotTransfer)
        //        {
        //            const auto& transfer =
        //                *userNonFundingUpdates.delta.wsSpotTransfer;

        //            std::cout << "Type: spotTransfer\n";
        //            std::cout << "Token: " << transfer.token << "\n";
        //            std::cout << "Amount: " << transfer.amount << "\n";
        //            std::cout << "USDC Value: " << transfer.usdcValue << "\n";
        //            std::cout << "User: " << transfer.user << "\n";
        //            std::cout << "Destination: " << transfer.destination << "\n";
        //            std::cout << "Fee: " << transfer.fee << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsAccountClassTransfer)
        //        {
        //            const auto& transfer =
        //                *userNonFundingUpdates.delta.wsAccountClassTransfer;

        //            std::cout << "Type: accountClassTransfer\n";
        //            std::cout << "USDC: " << transfer.usdc << "\n";
        //            std::cout << "To Perp: "
        //                << transfer.toPerp << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsSpotGenesis)
        //        {
        //            const auto& genesis =
        //                *userNonFundingUpdates.delta.wsSpotGenesis;

        //            std::cout << "Type: spotGenesis\n";
        //            std::cout << "Token: " << genesis.token << "\n";
        //            std::cout << "Amount: " << genesis.amount << "\n";
        //        }

        //        if (userNonFundingUpdates.delta.wsRewardsClaim)
        //        {
        //            const auto& rewards =
        //                *userNonFundingUpdates.delta.wsRewardsClaim;

        //            std::cout << "Type: rewardsClaim\n";
        //            std::cout << "Amount: " << rewards.amount << "\n";
        //        }

        //        std::cout << "========================================\n";
        //    }
        //);

        //ws.subscribeUserNonFundLedgerUpdates(
        //    "0x7fdafde5cfb5465924316eced2d3715494c517d1"
        //);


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
        //ws.run();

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
//
    return 0;

}