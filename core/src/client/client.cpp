#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <client.h>

bool client::sendCommand(
    const std::string& server_ip,
    uint16_t port,
    const std::string& payload,
    std::string& out_response)
    {

    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        std::cerr << "socket() failed: " << std::strerror(errno) << "\n";
        return false;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (::inet_pton(AF_INET, server_ip.c_str(), &addr.sin_addr) <= 0) {
        std::cerr << "Invalid IPv4 address: " << server_ip << "\n";
        ::close(fd);
        return false;
    }

    if (::connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "Failed to connect to " << server_ip << ":" << port
                << " (Is the server running?): " << std::strerror(errno) << "\n";
        ::close(fd);
        return false;
    }

    // Garante o envio completo mesmo em escritas parciais.
    size_t total_written = 0;
    while (total_written < payload.size()) {
        ssize_t written = ::write(fd, payload.data() + total_written, payload.size() - total_written);
        if (written < 0) {
            if (errno == EINTR) continue;
            std::cerr << "Failed to send command: " << std::strerror(errno) << "\n";
            ::close(fd);
            return false;
        }
        total_written += static_cast<size_t>(written);
    }

    char buf[1024];
    ssize_t n = 0;
    while (true) {
        n = ::read(fd, buf, sizeof(buf) - 1);
        if (n < 0 && errno == EINTR) continue;
        break;
    }

    ::close(fd);

    if (n > 0) {
        buf[n] = '\0';
        out_response.assign(buf, static_cast<size_t>(n));
        return true;
    }

    std::cerr << "Server closed the connection without responding.\n";
    return false;

} // sendCommand();