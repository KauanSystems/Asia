# cmake/settings.cmake

set(HEADER_PROG "program_config")
set(FILE_NAME "generated")
set(SERVICE_FILE "deploy")
set(HEADER_NAME "version.h")
set(BUILD_CONFIG "build_config")

set(PROJECT_AUTHOR "Kauan Gomes - [Drakkon].")
set(AUTHOR_CONTACT "Email Address - kauan.gomes@tutamail.com")
set(DEV_YEAR "2026")
string(TIMESTAMP CURRENT_YEAR "%Y")

set(HEADER_PROG_II "logo_embedded")
set(HEADER_NAME_II "logo.h")
set(LOGO_FILE "${CMAKE_CURRENT_SOURCE_DIR}/assets/logo/logo.txt")