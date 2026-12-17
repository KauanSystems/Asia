#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>
#include <cstdlib>

// Unix.
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// Program.
#include <registry.h>

#include <version.h>

namespace {

    int Send(Program::Args args) {
        if (args.size() < 1 || args[0] == nullptr || args[0][0] == '\0') {
            std::cerr << "Use: " << PROJECT_NAME << " <repo_name> [server_ip] [port].\n";
            return 1;
        }

        const std::string repo_name = args[0];
        if (repo_name.empty() || repo_name[0] == '-') {
            std::cerr << "Error: Repository name is invalid or not provided.\n";
            return 1;
        }

        // IP e porta opcionais.
        std::string server_ip = "127.0.0.1";
        uint16_t port = 8080;

        if (args.size() >= 2 && args[1] != nullptr && args[1][0] != '\0') {
            server_ip = args[1];
        }
        if (args.size() >= 3 && args[2] != nullptr && args[2][0] != '\0') {
            char* end_ptr = nullptr;
            errno = 0;
            long parsed_port = std::strtol(args[2], &end_ptr, 10);
            if (errno != 0 || end_ptr == args[2] || *end_ptr != '\0' || parsed_port <= 0 || parsed_port > 65535) {
                std::cerr << "Error: Invalid port number '" << args[2] << "'.\n";
                return 1;
            }
            port = static_cast<uint16_t>(parsed_port);
        }

        int fd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) {
            std::cerr << "socket() failed: " << std::strerror(errno) << "\n";
            return 1;
        }

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);

        if (::inet_pton(AF_INET, server_ip.c_str(), &addr.sin_addr) <= 0) {
            std::cerr << "Invalid IPv4 address: " << server_ip << "\n";
            ::close(fd);
            return 1;
        }

        if (::connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
            std::cerr << "Failed to connect to " << server_ip << ":" << port
                    << " (Is the server running?): " << std::strerror(errno) << "\n";
            ::close(fd);
            return 1;
        }

        const std::string msg = "CREATE " + repo_name + "\n";
        if (::write(fd, msg.data(), msg.size()) < 0) {
            std::cerr << "Failed to send command: " << std::strerror(errno) << "\n";
            ::close(fd);
            return 1;
        }

        char buf[1024];
        ssize_t n = ::read(fd, buf, sizeof(buf) - 1);
        if (n > 0) {
            buf[n] = '\0';
            std::string response(buf);
            if (response.rfind("OK", 0) == 0) {
                std::cout << response;
            } else {
                std::cerr << response;
                ::close(fd);
                return 1;
            }
        } else {
            std::cerr << "Server closed the connection without responding.\n";
            ::close(fd);
            return 1;
        }

        ::close(fd);
        return 0;
    } // Send();

const Program::AutoRegister kRegSend{
    {"--send", "-s", "send"}, &Send,
    "Send Menssage to Server.",
    "Command"
};

} // namespace.