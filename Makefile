PROJECT_NAME 	?= asia
BUILD_DIR 		:= build
BINARY_DIR 		:= cmake_files
REPO_DIR		:= /var/lib/toryshark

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
	# teste criação de repositorio.
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME) -s repo_A
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME) -s repo_B
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME) -s repo_C
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME) -s repo_D

s status:
	tree $(REPO_DIR)