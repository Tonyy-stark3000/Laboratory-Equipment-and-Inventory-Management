
# Compiler configuration
CC  = gcc
CXX = g++

# Directories
SRC_DIR   = src
TEST_DIR  = tests
BUILD_DIR = build

# Compiler flags
CPPFLAGS += -Iinclude

CFLAGS   = -std=c11 -Wall -Wextra -Wpedantic -g
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g

# Google Test libraries
LDLIBS = -lgtest -lgtest_main -pthread

# Application executable
APP = $(BUILD_DIR)/lab_manager

# Test executable
TEST_RUNNER = $(BUILD_DIR)/test_runner

# Source files
APP_SOURCES  = $(wildcard $(SRC_DIR)/*.c)
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)

# Application object files
APP_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(APP_SOURCES))

# Core object files (excluding main.c)
CORE_SOURCES = $(filter-out $(SRC_DIR)/main.c,$(APP_SOURCES))
CORE_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(CORE_SOURCES))

# Default target
.DEFAULT_GOAL := all

# Build everything required for normal application execution
.PHONY: all
all: $(APP)

# Run the interactive application
.PHONY: run
run: $(APP)
	./$(APP)

# Build application
$(APP): $(APP_OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

# Compile C source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# Build combined Google Test executable
$(TEST_RUNNER): $(TEST_SOURCES) $(CORE_OBJECTS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ $(LDLIBS) -o $@

# Run all tests
.PHONY: test
test: $(TEST_RUNNER)
	./$(TEST_RUNNER)

# Remove all generated build files
.PHONY: clean
clean:
	rm -f $(BUILD_DIR)/*
	
# Include generated dependency files
-include $(wildcard $(BUILD_DIR)/*.d)
