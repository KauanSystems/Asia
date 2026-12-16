#include <iostream>

#include <registry.h>
#include <version.h>

namespace {

	int Creator(Program::Args) {
	    std::cout << "\n\n"
		<< "Copyright: "<< PROJECT_AUTHOR << " "
		<< DEV_YEAR << " - " << CURRENT_YEAR << " ©.\n\n"
		<< AUTHOR_CONTACT << "\n\n";

	    return 0;
	} // Creator();

const Program::AutoRegister kRegCreator{
    {"--creator", "-c", "creator"}, &Creator,
    "Show Creator Contact.",
    "Flag"
};

} // namespace.