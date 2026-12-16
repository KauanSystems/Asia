#include <registry.h>

#include <algorithm>
#include <iostream>
#include <string_view>

int Program::rem_argc = 0;
const char* const* Program::rem_argv = nullptr;

namespace {
    std::vector<Program::Command>& Registry() {
        static std::vector<Program::Command> registry;
        return registry;
    }

    void Usage() {
		std::cout
		<< "\nUsage: "
		<< " <command>\n\n"
		<< "For Command Help Table Use: "
		<< " --help or -h.\n\n";
	} // Usage();
} // namespace

void Program::RegisterCommand(Command cmd) {
    if (!cmd.names.empty() && cmd.handler) {
        Registry().push_back(std::move(cmd));
    }
}

std::vector<Program::Command> Program::GetCommands() {
    return Registry();
}

int Program::Dispatch(int argc, const char* const argv[]) {
    if (argc < 2) {
        Usage();
        return 1;
    }

    const std::string_view target{argv[1]};
    rem_argc = argc - 2;
    rem_argv = (rem_argc > 0) ? (argv + 2) : nullptr;
    const Args args{rem_argv, static_cast<std::size_t>(rem_argc > 0 ? rem_argc : 0)};

    for (const auto& cmd : Registry()) {
        if (std::ranges::find(cmd.names, target) != cmd.names.end()) {
            return cmd.handler(args);
        }
    }

    Usage();
    return 1;
} // Dispatch();

Program::AutoRegister::AutoRegister(
    std::vector<std::string> names,
    Handler handler,
    std::string description,
    std::string type
) {
    RegisterCommand(Command{
        .names = std::move(names),
        .handler = handler,
        .description = std::move(description),
        .type = std::move(type),
    });
}