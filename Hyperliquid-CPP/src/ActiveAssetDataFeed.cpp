
#include "ActiveAssetDataFeed.h"

void ActiveAssetDataFeed::setCallback(
	Callback cb)
{
	callback_ = std::move(cb);
}

void ActiveAssetDataFeed::parse(const json& message)
{
	if (!message.contains("channel"))
		return;

	if (message["channel"] != "activeAssetData")
		return;

	const auto& data = message["data"];

	WsActiveAssetData activeAssetData;

	std::cout << "activeAssetCtx: " << data << "\n";

	//activeAssetCtx.coin = data["coin"];
	//activeAssetCtx.ctx.dayNtlVlm = data["ctx"]["dayNtlVlm"];
	//activeAssetCtx.ctx.prevDayPx = data["ctx"]["prevDayPx"];
	//activeAssetCtx.ctx.markPx = data["ctx"]["markPx"];

	//if (data["ctx"]["midPx"]) {
	//	activeAssetCtx.ctx.midPx = data["ctx"]["midPx"];
	//}

	//struct WsActiveAssetData {
	//	std::string user;
	//	std::string coin;
	//	int leverage //no interface of Leverage;
	//		std::array<uint64_t, 2> maxTradeSzs;
	//	std::array<uint64_t, 2> availableToTrade;
	//}
	activeAssetData.user = data["user"];
	activeAssetData.coin = data["coin"];
	activeAssetData.leverage.type = data["leverage"]["type"];
	activeAssetData.leverage.value = data["leverage"]["value"];
	activeAssetData.maxTradeSzs[0] = data["maxTradeSzs"][0];
	activeAssetData.maxTradeSzs[1] = data["maxTradeSzs"][1];
	activeAssetData.availableToTrade[0] = data["availableToTrade"][0];
	activeAssetData.availableToTrade[1] = data["availableToTrade"][1];

	if (callback_) callback_(activeAssetData);

}