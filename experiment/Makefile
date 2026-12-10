CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude

TARGET = tournament
SRC = $(wildcard src/*.c)
ARGS =

.PHONY: all clean run rebuild

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) $(ARGS)

rebuild: clean all

clean:
	rm -f $(TARGET)
