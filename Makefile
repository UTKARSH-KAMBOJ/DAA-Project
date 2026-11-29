CC=gcc
CFLAGS=-std=c17 -Wall -Wextra -pedantic -Iinclude
SRC=$(wildcard src/*.c)
TARGET=cyber_engine
all: $(TARGET)
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
run: $(TARGET)
	./$(TARGET)
clean:
	rm -f $(TARGET)

test: $(TARGET)
	sh tests/run_tests.sh

demo: $(TARGET)
	sh scripts/run_demo.sh

verify: clean all test demo
