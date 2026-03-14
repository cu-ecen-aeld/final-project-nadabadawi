#include "mqtt_client.h"
#include <iostream>

MQTTClient::MQTTClient(const std::string& host, int port)
    : host(host), port(port)
{
    mosquitto_lib_init();
    mosq = mosquitto_new(nullptr, true, this);
}

MQTTClient::~MQTTClient()
{
    mosquitto_destroy(mosq);
    mosquitto_lib_cleanup();
}

bool MQTTClient::connect()
{
    if (mosquitto_connect(mosq, host.c_str(), port, 60) != MOSQ_ERR_SUCCESS) {
        std::cerr << "MQTT connection failed\n";
        return false;
    }
    return true;
}

void MQTTClient::subscribe(const std::string& topic)
{
    mosquitto_subscribe(mosq, nullptr, topic.c_str(), 0);
}

void MQTTClient::setMessageCallback(MessageCallback cb)
{
    messageCallback = cb;
    mosquitto_message_callback_set(mosq, onMessage);
}

void MQTTClient::loopStart()
{
    mosquitto_loop_start(mosq);
}

void MQTTClient::loopStop()
{
    mosquitto_loop_stop(mosq, true);
}

void MQTTClient::onMessage(struct mosquitto *mosq,
                           void *userdata,
                           const struct mosquitto_message *msg)
{
    MQTTClient *client = static_cast<MQTTClient*>(userdata);

    if (!client->messageCallback)
        return;

    std::string topic(msg->topic);
    std::string payload((char*)msg->payload, msg->payloadlen);

    client->messageCallback(topic, payload);
}