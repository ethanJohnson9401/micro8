CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

TARGET = micro8
SRC = src/main.c src/cpu.c src/loader.c
HEADERS = src/cpu.h src/loader.h

TEST_TARGET = test_cpu
TEST_SRC = tests/test_cpu.c src/cpu.c

PROGRAM ?= examples/add.bin

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) "$(PROGRAM)"

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRC) src/cpu.h
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
