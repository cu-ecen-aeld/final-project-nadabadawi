#include "gateway.h"
#include <iostream>

Gateway::Gateway(const Config& cfg)
    : mqtt(cfg.mqtt_host, cfg.mqtt_port),
      config(cfg),
      db("gateway_buffer.db"),
      running(false)
{
}

Gateway::~Gateway()
{
    stop();
}

void Gateway::start()
{
    if (!driver.open_device()) {
        std::cerr << "Failed to initialize driver\n";
        return;
    }
    running = true;
    
    db.init();

    // MQTT message callback
    mqtt.setMessageCallback([this](const std::string& topic,
                                   const std::string& payload)
    {
        mqttMessages++;

        std::cout << "MQTT message: " << payload << std::endl;

        {
            std::lock_guard<std::mutex> lock(queueMutex);
            messageQueue.push(payload);
        }

        queueCV.notify_one();
    });

    if (!mqtt.connect()) {
        std::cerr << "MQTT connection failed\n";
        return;
    }

    mqtt.subscribe(config.subscribe_topic);
    mqtt.loopStart();

    // Start threads
    writerThread = std::thread(&Gateway::writerLoop, this);
    readerThread = std::thread(&Gateway::readerLoop, this);
    metricsThread = std::thread(&Gateway::metricsLoop, this);
}

void Gateway::stop()
{
    if (!running)
        return;

    running = false;

    queueCV.notify_all();

    mqtt.loopStop();

    if (writerThread.joinable())
        writerThread.join();

    if (readerThread.joinable())
        readerThread.join();

    if (metricsThread.joinable())
        metricsThread.join();

    driver.close_device();
}

void Gateway::writerLoop()
{
    while (running)
    {
        int id;
        std::string stored;

        // Step 1: replay buffered messages
        if (db.get_next_message(id, stored))
        {
            if (driver.write_data(stored))
            {
                std::cout << "Replayed buffered message\n";
                replayedMessages++;
                db.delete_message(id);
            }
            else
            {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }

            continue;
        }

        // Step 2: process new MQTT messages
        std::unique_lock<std::mutex> lock(queueMutex);

        queueCV.wait(lock, [this]
        {
            return !messageQueue.empty() || !running;
        });

        if (!running)
            break;

        std::string msg = messageQueue.front();
        messageQueue.pop();

        lock.unlock();

        if (!driver.write_data(msg) || msg == "buffer_test")
        {
            std::cout << "Driver write failed. Buffering message\n";
            bufferedMessages++;
            db.store_message(msg);
        }
        else
        {
            driverWrites++;
        }   
    }
}

void Gateway::readerLoop()
{
    while (running) {
        std::string data = driver.read_blocking();

        if (!data.empty()) {
            std::cout << "Driver data: " << data << std::endl;
        }
    }
}

void Gateway::metricsLoop()
{
    while (running)
    {
        std::this_thread::sleep_for(std::chrono::seconds(5));

        std::cout << "\n=== Gateway Metrics ===\n";
        std::cout << "MQTT messages received: " << mqttMessages << "\n";
        std::cout << "Driver writes: " << driverWrites << "\n";
        std::cout << "Buffered messages: " << bufferedMessages << "\n";
        std::cout << "Replayed messages: " << replayedMessages << "\n";
        std::cout << "=======================\n\n";
    }
}