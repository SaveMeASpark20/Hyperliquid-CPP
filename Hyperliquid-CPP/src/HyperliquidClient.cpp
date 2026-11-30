#include "HyperliquidClient.h"


HyperliquidClient::HyperliquidClient(const HpConfig& config)
    :httpClient_(config),
    signer_(config)
{
}

void HyperliquidClient::placeOrder(const OrderWire& order)
{
    
    OrderAction orderAction;
    orderAction.orders.push_back(order);
    orderAction.grouping = "na";

    // Sign payload    
    SignedL1Action signed_action =
        signer_.signL1Action(
            orderAction,
            ""       
        );

    json payload = signer_.toJson(signed_action);

    std::string response =
        httpClient_.post(
            "/exchange",
            payload.dump()
        );
    
    
        std::cout
        << "RESPONSE: \n"
        << response
        << "\n";
    
    

   
}

void HyperliquidClient::updateLeverage(const UpdateLeverageAction& leverage)
{   
    sendAction(leverage);
}


void HyperliquidClient::sendAction(const Action& action)
{
    
    // Sign payload    
    SignedL1Action signed_action =
        signer_.signL1Action(
            action,
            ""
        );

    json payload = signer_.toJson(signed_action);

    std::string response =
        httpClient_.post(
            "/exchange",
            payload.dump()
        );


    std::cout
        << "RESPONSE:\n"
        << response
        << std::endl;


}

