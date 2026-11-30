#ifndef HTTPCLIENT_H
#define HTTPCLIENT_H


#include <iostream>

#include <string>
#include "HyperliquidConfig.h"

class HttpClient
{
public:
    explicit HttpClient(const HpConfig& config);

    std::string post(
        const std::string& endpoint,
        const std::string& body
    );
private:
    std::string host_;
    std::string port_;
};

#endif