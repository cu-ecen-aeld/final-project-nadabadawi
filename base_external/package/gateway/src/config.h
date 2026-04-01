#pragma once

#include <string>

struct Config
{
    std::string mqtt_host;
    int mqtt_port;
    std::string subscribe_topic;
    std::string device_path;
};

Config load_config(const std::string& filename);