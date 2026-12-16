#include <iostream>
#include <fstream>
#include <filesystem>

#include <registry.h>
#include <version.h>

#include <client.h>

namespace {

	int Send(Program::Args) {
	    client c;
        c.Client();

		return 0;
	} // Logo();

const Program::AutoRegister kRegSend{
    {"--send", "-s", "send"}, &Send,
    "Send Message to Server.",
    "Command"
};

} // namespace.