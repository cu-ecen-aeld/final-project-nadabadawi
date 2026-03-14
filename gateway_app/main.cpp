#include "gateway.h"
#include "config.h"

#include <iostream>
#include <csignal>
#include <unistd.h>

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
    signal(SIGINT, signalHandler);

    Config cfg = load_config("config.json");

    Gateway gateway(cfg);
    gatewayPtr = &gateway;

    gateway.start();

    while (true)
        pause();

    return 0;
}