CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude

TARGET = tournament
SRC = $(wildcard src/*.c)

.PHONY: all clean run rebuild

rebuild: clean all

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

