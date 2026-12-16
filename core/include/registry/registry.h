#pragma once

#include <span>
#include <string>
#include <vector>

class Program {
public:
    using Args = std::span<const char* const>;
    using Handler = int(*)(Args);

    struct Command {
        std::vector<std::string> names;
        Handler handler = nullptr;
        std::string description;
        std::string type;
    };

    struct AutoRegister {
        AutoRegister(
        std::vector<std::string> names,
        Handler handler,
        std::string description,
        std::string type
        );
    };

    static int rem_argc;
    static const char* const* rem_argv;

    static void RegisterCommand(Command cmd);
    static std::vector<Command> GetCommands();
    static int Dispatch(int argc, const char* const argv[]);
};