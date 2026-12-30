.DEFAULT_GOAL := all

PROJECT := Shadowbound
BUILD_DIR := build
BUILD_TYPE ?= Debug
JOBS ?= 2

CMAKE := cmake

CONFIG_LOG := cmake_config.log
BUILD_LOG := cmake_build.log

.PHONY: all configure build clean rebuild run logs warnings errors info help

all: build

configure:
	@mkdir -p $(BUILD_DIR)
	@$(CMAKE) -S . -B $(BUILD_DIR) \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
		2>&1 | tee $(CONFIG_LOG) | tail -n 5

build: configure
	@$(CMAKE) --build $(BUILD_DIR) --parallel $(JOBS) \
		2>&1 | tee $(BUILD_LOG) | tail -n 15

clean:
	@rm -rf $(BUILD_DIR)
	@rm -f $(CONFIG_LOG) $(BUILD_LOG)
	@echo "Build files cleaned."

rebuild: clean build

run: build
	@./$(BUILD_DIR)/$(PROJECT)

logs:
	@echo "=== CONFIGURATION LOG ==="
	@cat $(CONFIG_LOG) 2>/dev/null || true
	@echo ""
	@echo "=== BUILD LOG ==="
	@cat $(BUILD_LOG) 2>/dev/null || true

warnings:
	@grep -i "warning" $(BUILD_LOG) || echo "No warnings found."

errors:
	@grep -i "error" $(BUILD_LOG) || echo "No errors found."

info:
	@echo "=== PROJECT INFORMATION ==="
	@echo "Project: $(PROJECT)"
	@echo "Build type: $(BUILD_TYPE)"
	@echo "Parallel jobs: $(JOBS)"
	@echo ""
	@grep "Built target" $(BUILD_LOG) 2>/dev/null || true
	@grep "CMAKE_BUILD_TYPE:" $(CONFIG_LOG) 2>/dev/null || true

help:
	@echo "Shadowbound Build System"
	@echo ""
	@echo "make              - Configure and build"
	@echo "make configure    - Configure CMake"
	@echo "make build        - Build project"
	@echo "make clean        - Remove build files"
	@echo "make rebuild      - Clean and rebuild"
	@echo "make run          - Build and run game"
	@echo "make warnings     - Show compiler warnings"
	@echo "make errors       - Show compiler errors"
	@echo "make logs         - Show build logs"
	@echo "make info         - Show build information"
	@echo ""
	@echo "Options:"
	@echo "BUILD_TYPE=Debug|Release"
	@echo "JOBS=2"
