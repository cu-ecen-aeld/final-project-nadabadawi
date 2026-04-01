#pragma once

#include "driver_interface.h"
#include "mqtt_client.h"
#include "config.h"
#include "db_buffer.h"

#include <thread>
#include <atomic>
#include <queue>
#include <mutex>
#include <condition_variable>

class Gateway
{
public:
    Gateway(const Config& cfg);
    ~Gateway();

    void start();
    void stop();

private:
    void forwarding_loop();
    void readerLoop();
    void metricsLoop();
    void writerLoop();

    DBBuffer db;

    int httpSent = 0;

    DriverInterface driver;
    MQTTClient mqtt;

    Config config;   // <-- ADD THIS LINE

    std::atomic<bool> running;

    std::thread forwardingThread;
    std::thread readerThread;
    std::thread metricsThread;
    std::thread writerThread;

    std::queue<std::string> messageQueue;
    std::mutex queueMutex;
    std::condition_variable queueCV;

    std::atomic<int> mqttMessages{0};
    std::atomic<int> driverWrites{0};
    std::atomic<int> bufferedMessages{0};
    std::atomic<int> replayedMessages{0};
};