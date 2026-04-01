#pragma once

#include <mosquitto.h>
#include <functional>
#include <string>

class MQTTClient {
public:
    using MessageCallback =
        std::function<void(const std::string&, const std::string&)>;

    MQTTClient(const std::string& host, int port);
    ~MQTTClient();

    bool connect();
    void subscribe(const std::string& topic);

    void setMessageCallback(MessageCallback cb);

    void loopStart();
    void loopStop();

private:
    static void onMessage(struct mosquitto *mosq,
                          void *userdata,
                          const struct mosquitto_message *msg);

    struct mosquitto *mosq;
    std::string host;
    int port;

    MessageCallback messageCallback;
};