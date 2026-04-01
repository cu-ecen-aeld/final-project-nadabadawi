#include "config.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

Config load_config(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Failed to open config file: " << filename << "\n";
        exit(1);
    }

    json j;
    file >> j;

    Config cfg;

    cfg.mqtt_host = j["mqtt_host"];
    cfg.mqtt_port = j["mqtt_port"];
    cfg.subscribe_topic = j["subscribe_topic"];
    cfg.device_path = j["device_path"];

    return cfg;
}