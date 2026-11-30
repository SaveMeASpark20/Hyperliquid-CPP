#ifndef WSCONNECT_H
#define WSCONNECT_H

#include <string>
#include <string_view>
#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl/context.hpp>

#include "Dispatcher.h"
#include "AllMids.h" 
#include "HyperliquidConfig.h"

// Accessing SharedMarketData definitions

namespace beast = boost::beast;
//namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
namespace ssl = net::ssl;

using tcp = net::ip::tcp;


//class TradeFeed;

class Dispatcher;

class WSConnect
{

public:
	explicit WSConnect(const HpConfig& config);

	void connect();

	Dispatcher& dispatcher()
	{
		return dispatcher_;
	};

	void subscribeBBO(std::string_view coin);
	void subscribeTrades(std::string_view coin);
	void subscribeL2Book(std::string_view coin);
	void subscribeUserEvent(std::string_view user);
	void subscribeUserFills(std::string_view user, bool isAggregateByTime = false);
	void subscribeCandle(std::string_view coin, std::string_view interval);
	void subscribeOrderUpdate(std::string_view user);
	void subscribeUserFunding(std::string_view user);
	void subscribeActiveAssetCtx(std::string_view coin);
	void subscribeActiveAssetData(std::string_view coin, std::string_view user);
	void subscribeUserNonFundLedgerUpdates(std::string_view user);
	void run();



private:
	//TradeFeed* tradeFeed_ = nullptr;
	net::io_context ioc_;
	ssl::context ssl_;
	websocket::stream<
		beast::ssl_stream<tcp::socket>
	> ws_;
	beast::flat_buffer buffer_;
	Dispatcher dispatcher_;

	std::string host_;
	std::string port_;
};


//class HyperliquidWSListener {
//private:
//	boost::asio::io_context ioc;
//	boost::asio::ssl::context ctx;
//	boost::beast::websocket::stream<boost::asio::ssl::stream<boost::asio::ip::tcp::socket>> ws;
//	SharedMarketData& marketDataRef;
//
//	HttpClient httpClient_;
//
//public:
//	// Pass references to share memory footprint states
//	HyperliquidWSListener(SharedMarketData& sharedState);
//
//	// Main thread execution caller block
//	void startStreamLoop();
//};

#endif