CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra
SRCS := $(wildcard src/*.cpp)
TARGET := build/app
all: $(TARGET)
	@$(TARGET) < /dev/null > /dev/null 2>&1 || true
$(TARGET): $(SRCS) $(wildcard src/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)
clean:
	rm -rf build
.PHONY: all clean
