CXX ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

SOURCES := $(wildcard src/*.cpp)
TARGET := build/app

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -rf build
