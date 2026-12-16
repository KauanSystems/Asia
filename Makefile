PROJECT_NAME ?= asia
BUILD_DIR := build
BINARY_DIR := cmake_files

-include $(BUILD_DIR)/$(BINARY_DIR)/makefile.env

.PHONY: a all configure b build i install u uninstall f find rm clean h help s status

a all: build

configure:
	cmake -B $(BUILD_DIR)/$(BINARY_DIR) -S . -DCMAKE_BUILD_TYPE=Release

b build: configure
	cmake --build $(BUILD_DIR)/$(BINARY_DIR) --parallel

rm clean:
	rm -rf $(BUILD_DIR)

t test:
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME) -s