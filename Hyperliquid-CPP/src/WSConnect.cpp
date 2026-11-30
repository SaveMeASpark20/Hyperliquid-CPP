#include "WSConnect.h"
#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl/context.hpp>
#include <boost/asio/steady_timer.hpp>
#include <nlohmann/json.hpp>
#include <iostream>

//#include "OrderBook.h"


namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
namespace ssl = net::ssl;

using tcp = net::ip::tcp;
using json = nlohmann::json;


WSConnect::WSConnect(const HpConfig& config)
	:ssl_(ssl::context::tlsv12_client),
	ws_(ioc_, ssl_),
	host_(config.wsHost),
	port_(config.apiPort)
{
};

void WSConnect::connect()
{
	try
	{
		tcp::resolver resolver{ ioc_ };
		auto const results = resolver.resolve(host_, port_);
		// TCP Connect: Establishes a reliable "pipe" using the 3-Way Handshake. 
// Takes 1.5 to 3 round trips. Guarantees no data is lost or out of order.
		net::connect(beast::get_lowest_layer(ws_), results.begin(), results.end());

		if (!SSL_set_tlsext_host_name(ws_.next_layer().native_handle(), host_.c_str()))
		{
			throw beast::system_error(
				beast::error_code(
					static_cast<int>(::ERR_get_error()),
					net::error::get_ssl_category()),
				"Failed to set SNI Hostname");
		}
		// TLS Handshake: The "Secret Whisper." Swaps encryption keys so the pipe is secure.
		// Takes 2 round trips in TLS 1.2.
		ws_.next_layer().handshake(ssl::stream_base::client);
		// WebSocket Handshake: Upgrades the "pipe" from a standard website request 
		// to a permanent, two-way live stream.
		ws_.handshake(host_, "/ws");

	}
	catch (std::exception const& e) {
		std::cerr << "Error: " << e.what() << "\n";
	}
};

void WSConnect::subscribeBBO(std::string_view coin) {
	json subscribe_msg = {
			{"method", "subscribe"},
			{"subscription", {
				{"type", "bbo"},
				{"coin", coin}
			}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;) {
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));

	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeTrades(std::string_view coin) {
	json subscribe_msg = {
			{"method", "subscribe"},
			{"subscription", {
				{"type", "trades"},
				{"coin", coin}
			}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;) {
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));

	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeL2Book(std::string_view coin) {
	json subscribe_msg = {
			{"method", "subscribe"},
			{"subscription", {
				{"type", "l2Book"},
				{"coin", coin}
			}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;) {
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	//std::cout << response << '\n';
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeUserEvent(std::string_view user) {
	json subscribe_msg = {
			{"method", "subscribe"},
			{"subscription", {
				{"type", "userEvents"},
				{"user", user}
			}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;) {
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	//std::cout << response << '\n';
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeUserFills(std::string_view user, bool isAggregrateByTime)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "userFills"},
			{"user", user},
			{"aggregrateByTime", isAggregrateByTime}
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeCandle(std::string_view coin, std::string_view interval)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "candle"},
			{"coin", coin},
			{"interval", interval}
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeOrderUpdate(std::string_view user)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "orderUpdates"},
			{"user", user},
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeUserFunding(std::string_view user)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "userFundings"},
			{"user", user},
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeActiveAssetCtx(std::string_view coin)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "activeAssetCtx"},
			{"coin", coin},
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeActiveAssetData(std::string_view coin, std::string_view user)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "activeAssetData"},
			{"coin", coin},
			{"user", user},
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::subscribeUserNonFundLedgerUpdates(std::string_view user)
{
	json subscribe_msg = {
		{"method", "subscribe"},
		{"subscription", {
			{"type", "userNonFundingLedgerUpdates"},
			{"user", user},
		}}
	};

	ws_.write(net::buffer(subscribe_msg.dump()));

	//for (;;)
	//{
	//	buffer_.consume(buffer_.size());
	//	ws_.read(buffer_);
	//	auto response = json::parse(beast::buffers_to_string(buffer_.data()));
	//	dispatcher_.dispatch(response);
	//}
}

void WSConnect::run()
{
	for (;;)
	{
		buffer_.consume(buffer_.size());
		ws_.read(buffer_);

		auto response = json::parse(
			beast::buffers_to_string(buffer_.data())
		);
		dispatcher_.dispatch(response);
	}
}

//HyperliquidWSListener::HyperliquidWSListener(SharedMarketData& sharedState)
//	: ctx(boost::asio::ssl::context::tlsv13_client),
//	ws(ioc, ctx),
//	marketDataRef(sharedState)
//{
//	ctx.set_verify_mode(boost::asio::ssl::verify_none);
//}
//
//void startHeartbeatLoop(boost::beast::websocket::stream<boost::asio::ssl::stream<boost::asio::ip::tcp::socket>>& ws, boost::asio::io_context& ioc)
//{
//	std::thread([&ws]() {
//		while (true) {
//			std::this_thread::sleep_for(std::chrono::seconds(15));
//
//			try
//			{
//				std::string pingMsg = R"({"method":"ping"})";
//
//				if (boost::beast::get_lowest_layer(ws).is_open())
//				{
//					ws.write(boost::asio::buffer(pingMsg));
//				}
//			}
//			catch (const std::exception& e)
//			{
//				std::cerr << "[Heartbeat error] failed to write ping:" << e.what() << "\n";
//				break;
//			}
//		}
//
//		}).detach();
//};

//bool bootstrapExchangeMetadata(SharedMarketData& marketData, std::string body)
//{
//	try
//	{
//		std::cout << "[Bootstrap] Downloading live asset metadata universes...\n";
//
//		std::string body = httpClient_.post("info", body);
//
//		//boost::asio::io_context ioc;
//		//ssl::context ctx{ ssl::context::tlsv13_client };
//		//ctx.set_verify_mode(ssl::verify_none);
//
//		//tcp::resolver resolver{ ioc };
//
//		//boost::beast::ssl_stream<boost::beast::tcp_stream> stream{ ioc, ctx };
//
//		//auto const results = resolver.resolve("api.hyperliquid.xyz", "443");
//		//boost::beast::get_lowest_layer(stream).connect(results);
//
//		//SSL_set_tlsext_host_name(stream.native_handle(), "api.hyperliquid.xyz");
//		//stream.handshake(ssl::stream_base::client);
//
//		//http::request<http::string_body> req{ http::verb::post, "/info", 11 };
//
//		//req.set(http::field::host, "api.hyperliquid.xyz");
//		//req.set(http::field::content_type, "application/json");
//		//req.body() = R"({"type":")" + typeRequest + R"("})";
//		//req.prepare_payload();
//
//		//http::write(stream, req);
//
//		//boost::beast::flat_buffer buffer;
//		//http::response<http::string_body> res;
//		//http::read(stream, buffer, res);
//
//		//std::cout << "\n==== RAW RESPONSE =====\n";
//		//std::cout << res.body() << "\n";
//		//std::cout << "===========================";
//
//		simdjson::ondemand::parser parser;
//		simdjson::padded_string json_buffer(body);
//		simdjson::ondemand::document doc = parser.iterate(json_buffer);
//		//simdjson::ondemand::array tokensArray = doc["tokens"].get_array();
//		//std::unordered_map<int, std::pair<std::string, int>> tokenIndexMap;
//
//		std::cout << "doc: " << doc <<"\n";
//
//		//for (auto token : tokensArray)
//		//{
//		//	std::string_view name = token["name"].get_string();
//		//	int index = static_cast<int>(token["index"].get_int64());
//		//	int szDecimals = static_cast<int>(token["szDecimals"].get_int64());
//
//		//	tokenIndexMap[index] = { std::string(name), szDecimals };
//		//}
//
//		//simdjson::ondemand::array universes = doc["spotMarkets"].get_array();
//
//		//for (auto market : universes)
//		//{
//		//	std::string_view rawSpotName = market["name"].get_string();
//		//	int index = static_cast<int>(market["index"].get_int64());
//
//		//	std::string wireSpotKey = "@" + std::to_string(index);
//
//		//	simdjson::ondemand::array tokens = market["tokens"].get_array();
//
//		//	auto firstTokenIt = tokens.begin();
//		//	int baseTokenIdx = static_cast<int>((*firstTokenIt).get_int64());
//
//		//	if (tokenIndexMap.find(baseTokenIdx) != tokenIndexMap.end())
//		//	{
//		//		auto& pairInfo = tokenIndexMap[baseTokenIdx];
//		//		std::string cleanTicker = pairInfo.first;
//		//		int szDec = pairInfo.second;
//
//		//		int pxDec = std::max(0, 8 - szDec);
//
//		//		marketData.registerAsset(wireSpotKey, cleanTicker, pxDec, szDec);
//		//		marketData.registerAsset(std::string(rawSpotName), cleanTicker, pxDec, szDec);
//
//		//		int perpPxDec = std::max(0, 6 - szDec);
//		//		marketData.registerAsset(cleanTicker + "-PERP", cleanTicker, perpPxDec, szDec);
//		//		marketData.registerAsset(cleanTicker, cleanTicker, perpPxDec, szDec);
//		//	}
//		//}
//
//		std::cout << "[Boostrap] Success! Mapped active spot symbols to matching perps.\n";
//		return true;
//	}catch (const std::exception& e)
//	{
//		std::cerr << "[Boostrap Failure] Core exception: " << e.what() << "\n";
//		return false;
//	}
//}

// Execution stream pipeline loop
//void HyperliquidWSListener::startStreamLoop() 
//{
//	std::string hostname = "api.hyperliquid.xyz";
//	boost::asio::ip::tcp::resolver resolver{ ioc };
//	auto const results = resolver.resolve(hostname, "443");
//
//	// 1. Establish the base TCP connection socket
//	boost::asio::connect(boost::beast::get_lowest_layer(ws), results);
//
//	// =========================================================================
//	// 🚨 FIX LINES: ENFORCE SNI HOSTNAME IDENTIFICATION TO STOP HANDSHAKE ALERTS
//	// =========================================================================
//	if (!SSL_set_tlsext_host_name(ws.next_layer().native_handle(), hostname.c_str())) 
//	{
//		throw boost::system::system_error(
//			static_cast<int>(::ERR_get_error()),
//			boost::asio::error::get_ssl_category(),
//			"Failed to set SNI Hostname parameter context structural mapping"
//		);
//	}
//	// =========================================================================
//
//	// 2. Perform SSL/TLS security handshake encryption sequence (Now passes smoothly!)
//	ws.next_layer().handshake(boost::asio::ssl::stream_base::client);
//
//	// 3. Establish WebSocket Layer protocols over verified parameters
//	ws.handshake(hostname, "/ws");
//
//	// Subscription trigger string configuration
//	std::string subscriptionMsg = R"({"method":"subscribe","subscription":{"type":"allMids"}})";
//	ws.write(boost::asio::buffer(subscriptionMsg));
//
//	std::cout << "[WS Engine] Pure connection stream online. Listening securely...\n";
//
//	startHeartbeatLoop(ws, ioc);
//	std::cout << "[WS Engine] Heartbeat monitor routine active (15s interval) \n";
//
//	Dispatcher dispatcher;
//
//	while (true) {
//		boost::beast::flat_buffer buffer;
//		ws.read(buffer);
//
//		std::string incomingText = boost::beast::buffers_to_string(buffer.data());
//		//std::cout << incomingText << "\n";
//
//		// Push payload forward down the dispatcher path immediately
//		dispatcher.routeIncomingMessage(incomingText, marketDataRef);
//	}
//}
//
