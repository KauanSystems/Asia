#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>

// Unix.
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

// Program.
#include <registry.h>

#include <version.h>

namespace {

    int Send(Program::Args args) {
        if (args.size() < 1 || args[0] == nullptr || args[0][0] == '\0') {
            std::cerr << "Use: " << PROJECT_NAME << " <repo_name> [socket_path].\n";
            return 1;
        }

        const std::string repo_name = args[0];
        if (repo_name.empty() || repo_name[0] == '-') {
            std::cerr << "Error: Repository name is invalid or not provided.\n";
            return 1;
        }

        // O caminho do socket é opcional.
        std::string sock_path = "/run/toryshark/toryshark.sock";
        if (args.size() >= 2 && args[1] != nullptr && args[1][0] != '\0') {
            sock_path = args[1];
        }

        int fd = ::socket(AF_UNIX, SOCK_STREAM, 0);
        if (fd < 0) {
            std::cerr << "socket() failed: " << std::strerror(errno) << "\n";
            return 1;
        }

        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        if (sock_path.size() >= sizeof(addr.sun_path)) {
            std::cerr << "Socket path is invalid or too long.\n";
            ::close(fd);
            return 1;
        }
        std::strncpy(addr.sun_path, sock_path.c_str(), sizeof(addr.sun_path) - 1);

        if (::connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
            std::cerr << "Failed to connect to " << sock_path 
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