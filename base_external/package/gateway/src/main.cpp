#include "gateway.h"
#include "config.h"

#include <iostream>
#include <csignal>
#include <unistd.h>
#include "http_client.h"
using namespace std;

#define CONFIG_PATH "/etc/gateway/config.json"

Gateway* gatewayPtr = nullptr;

void signalHandler(int)
{
    std::cout << "\nShutting down gateway...\n";

    if (gatewayPtr)
        gatewayPtr->stop();

    exit(0);
}

int main()
{
    cout << "Starting gateway...\n";

    signal(SIGINT, signalHandler);

    Config cfg = load_config(CONFIG_PATH);

    Gateway gateway(cfg);
    gatewayPtr = &gateway;

    gateway.start();

    send_http("{\"msg\":\"hello from gateway\"}");

    while (true)
        pause();

    return 0;
}