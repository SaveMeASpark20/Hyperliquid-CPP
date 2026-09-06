
#include "ActiveAssetCtxFeed.h"

void ActiveAssetCtxFeed::setCallback(
	Callback cb)
{
	callback_ = std::move(cb);
}

void ActiveAssetCtxFeed::parse(const json& message)
{
	std::cout << "1. parse() called\n";

	if (!message.contains("channel"))
	{
		std::cout << "2. no channel\n";
		return;
	}

	std::cout << "3. channel exists\n";

	if (message["channel"] != "activeAssetCtx" && message["channel"] != "activeSpotAssetCtx")
	{
		std::cout << "4. wrong channel\n";
		return;
	}

	std::cout << "5. correct channel\n";

	const auto& asset = message["data"];

	std::cout << "6. data exists\n";

	WsActiveAssetsSpotOrPerp activeAsset;

	std::cout << "7. struct created\n";

	std::cout << "WsActiveAssetsSpotOrPerp: "
		<< asset.dump()
		<< "\n";

	//const auto& asset = message["data"];
	//WsActiveAssetsSpotOrPerp activeAsset;

	//std::cout << "WsActiveAssetsSpotOrPerp: " << asset << "\n";
	
	if (asset["coin"].get<std::string>().starts_with("@"))
	{
		activeAsset.spotAsset.emplace();
		activeAsset.spotAsset->coin = asset["coin"];
		activeAsset.spotAsset->ctx.circulatingSupply = asset["ctx"]["circulatingSupply"];
		activeAsset.spotAsset->ctx.dayNtlVlm = asset["ctx"]["dayNtlVlm"];
		activeAsset.spotAsset->ctx.prevDayPx = asset["ctx"]["prevDayPx"];
		activeAsset.spotAsset->ctx.markPx = asset["ctx"]["markPx"];

		if (asset["ctx"].contains("midPx") && !asset["ctx"]["midPx"].is_null()) {
			activeAsset.spotAsset->ctx.midPx = asset["ctx"]["midPx"];
		}
	}
	else
	{
		activeAsset.perpAsset.emplace();
		activeAsset.perpAsset->coin = asset["coin"];
		activeAsset.perpAsset->ctx.dayNtlVlm = asset["ctx"]["dayNtlVlm"];
		activeAsset.perpAsset->ctx.prevDayPx = asset["ctx"]["prevDayPx"];
		activeAsset.perpAsset->ctx.markPx = asset["ctx"]["markPx"];

		if (asset["ctx"].contains("midPx") && !asset["ctx"]["midPx"].is_null()) {
			activeAsset.perpAsset->ctx.midPx = asset["ctx"]["midPx"];
		}
		activeAsset.perpAsset->ctx.funding = asset["ctx"]["funding"];
		activeAsset.perpAsset->ctx.openInterest = asset["ctx"]["openInterest"];
		activeAsset.perpAsset->ctx.oraclePx = asset["ctx"]["oraclePx"];

	}

	if (callback_) callback_(activeAsset);


}