CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
CPPFLAGS = -Isrc

BUILD_DIR := build
TARGET := $(BUILD_DIR)/app
SOURCES := src/lexer.cpp src/domain.cpp src/registry.cpp src/ops.cpp \
           src/journal.cpp src/search.cpp src/metrics.cpp src/main.cpp
OBJECTS := $(SOURCES:src/%.cpp=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@

$(BUILD_DIR)/%.o: src/%.cpp src/common.hpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
