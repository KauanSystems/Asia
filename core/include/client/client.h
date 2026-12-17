#pragma once

#include <cstdint>
#include <string>

class client {
public:
    bool sendCommand(const std::string& server_ip,
                 uint16_t port,
                 const std::string& payload,
                 std::string& out_response);
};
