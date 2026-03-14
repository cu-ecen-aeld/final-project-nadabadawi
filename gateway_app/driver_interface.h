#pragma once
#include <string>

class DriverInterface {
public:
    DriverInterface();
    ~DriverInterface();

    bool open_device();
    void close_device();

    bool write_data(const std::string& data);
    std::string read_blocking();

private:
    int fd;
};