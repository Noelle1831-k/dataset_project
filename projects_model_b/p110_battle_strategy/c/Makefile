CC ?= gcc
CFLAGS := -std=c11 -O2 -Wall -Wextra
LDFLAGS := -lm
SRCS := $(wildcard src/*.c)
TARGET := build/app
all: $(TARGET)
	@$(TARGET) < /dev/null > /dev/null 2>&1 || true
$(TARGET): $(SRCS) $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)
clean:
	rm -rf build
.PHONY: all clean
