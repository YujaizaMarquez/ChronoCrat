BUILD_DIR ?= build
TARGET_NAME = ChronoCrat

ifeq ($(OS),Windows_NT)
    EXECUTABLE = $(BUILD_DIR)/bin/$(TARGET_NAME).exe
else
    EXECUTABLE = $(BUILD_DIR)/bin/$(TARGET_NAME)
endif

.PHONY: all configure build run clean

all: build

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release

build: configure
	cmake --build $(BUILD_DIR) --config Release --parallel 4

run: build
	./$(EXECUTABLE)

clean:
	cmake -E rm -rf $(BUILD_DIR)