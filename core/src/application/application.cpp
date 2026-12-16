#include <application.h>

#include <registry.h>

int application::run(int argc, char* argv[]) {
    return Program::Dispatch(argc, argv);
}