#include "WSConnect.h"
#include "Dispatcher.h"
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl/stream.hpp>
#include <iostream>

class HyperliquidWSListener {
private:
	boost::asio::io_context ioc;
	ssl::context ctx{ ssl::context::tlsv13_client };
	websocket::stream<ssl::stream<tcp::socket>> ws{ ioc, ctx };

	SharedMarketData& marketDataRef;
	Dispatcher dispatcher;

public:
	HyperliquidWSListener(SharedMarketData% sharedState)
		: marketDataRef(sharedState)
	{
		ctx.set_verify_mode(ssl::verify_none);
	}

	void startStreamLoop()
	{
		tcp::resolver resolver{ ioc };
		auto const results = resolver.resolve("api.hyperliquid.xyz", "443");

		boost::asio::connect(boost::beast::get_lowest_layer(ws), results);
		ws.next_layer().handshake(ssl::stream_base::client);
		ws.handshake("api.hyperliquid.xyz", "/ws");

		std::string subscriptionMsg = R"({"method": "subscribe", "subscription":{"type":allMids}})";
		ws.write(boost::asio::buffer(subscriptionMsg));

		std::cout << "[WS Engine] Pure connection stream online. Listening... \n";

		while (true) {
			boost::beast::flat_buffer buffer;
			ws.read(buffer);

			std::string incomingText = boost::beast::buffers_to_string(buffer.data());

			dispatcher.routeIncomingMessage(incomingText, marketDataRef);
		}

	}

};