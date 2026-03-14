#include "driver_interface.h"
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

DriverInterface::DriverInterface() : fd(-1) {}

DriverInterface::~DriverInterface() {
    if (fd >= 0) close(fd);
}

bool DriverInterface::open_device() {
    fd = open("/dev/iot_buffer", O_RDWR);
    if (fd < 0) {
        perror("Failed to open /dev/iot_buffer");
        return false;
    }
    return true;
}

void DriverInterface::close_device() {
    if (fd >= 0) close(fd);
}

bool DriverInterface::write_data(const std::string& data) {
    return write(fd, data.c_str(), data.size()) > 0;
}

std::string DriverInterface::read_blocking() {
    char buffer[256] = {0};
    int bytes = read(fd, buffer, sizeof(buffer));
    if (bytes > 0)
        return std::string(buffer, bytes);
    return "";
}
