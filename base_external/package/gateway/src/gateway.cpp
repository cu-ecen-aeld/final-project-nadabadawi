#include "gateway.h"
#include <iostream>
#include "http_client.h"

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
    forwardingThread = std::thread(&Gateway::forwarding_loop, this);
    readerThread = std::thread(&Gateway::readerLoop, this);
    metricsThread = std::thread(&Gateway::metricsLoop, this);
    writerThread = std::thread(&Gateway::writerLoop, this);
}

void Gateway::stop()
{
    if (!running)
        return;

    running = false;

    queueCV.notify_all();

    mqtt.loopStop();

    if (forwardingThread.joinable())
        forwardingThread.join();

    if (readerThread.joinable())
        readerThread.join();

    if (metricsThread.joinable())
        metricsThread.join();

    if (writerThread.joinable())
        writerThread.join();

    driver.close_device();
}

void Gateway::writerLoop()
{
    while (running) {
        std::unique_lock<std::mutex> lock(queueMutex);

        queueCV.wait(lock, [this]() {
            return !messageQueue.empty() || !running;
        });

        if (!running) break;

        std::string msg = messageQueue.front();
        messageQueue.pop();

        lock.unlock();

        std::cout << "[WRITER] Writing to driver: " << msg << std::endl;

        if (driver.write_data(msg)) {
            driverWrites++;
        } else {
            std::cout << "[WRITER] Driver write failed\n";
        }
    }
}

void Gateway::forwarding_loop() {
    while (running) {
        int id;
        std::string msg;

        if (db.get_next_message(id, msg)) {
            std::string json = "{\"msg\":\"" + msg + "\"}";

            if (send_http(json)) {
                httpSent++;
                std::cout << "[HTTP] Sent: " << msg << "\n";
                db.delete_message(id);
            } else {
                std::cout << "[HTTP] Failed, retry later\n";
                std::this_thread::sleep_for(std::chrono::seconds(5));
            }
        } else {
            std::this_thread::sleep_for(std::chrono::seconds(2));  // no messages
        }
    }
}

void Gateway::readerLoop()
{
    while (running) {
        std::string data = driver.read_blocking();

        if (!data.empty()) {
            std::cout << "[READER] Got: " << data << std::endl;

            db.store_message(data); 
        }
    }
}

void Gateway::metricsLoop()
{
    while (running)
    {
        std::this_thread::sleep_for(std::chrono::seconds(5));

        int dbCount = db.count_messages();

        std::cout << "\n=== Gateway Metrics ===\n";
        std::cout << "MQTT messages received: " << mqttMessages << "\n";
        std::cout << "Driver writes: " << driverWrites << "\n";
        std::cout << "Messages in DB (buffered): " << dbCount << "\n";
        std::cout << "HTTP messages sent: " << httpSent << "\n";
        std::cout << "=======================\n\n";
    }
}