CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c11
BUILD_DIR := build
TARGET := $(BUILD_DIR)/hello

.PHONY: all clean

all: $(TARGET)

$(TARGET): main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) main.c

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
