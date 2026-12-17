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
#include <client.h>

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

    const std::string msg = "CREATE " + repo_name + "\n";
    std::string response;
    
    client c;
    if (!c.sendCommand(server_ip, port, msg, response)) {
        return 1;
    }

    if (response.rfind("OK", 0) == 0) {
        std::cout << response;
        return 0;
    }

    std::cerr << response;
    return 1;
}

const Program::AutoRegister kRegSend{
    {"--send", "-s", "send"}, &Send,
    "Send Menssage to Server.",
    "Command"
};

} // namespace.