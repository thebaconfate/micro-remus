CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c99 -I src/include -g
SRC = main.c $(shell find src -name '*.c')
OBJ = $(SRC:.c=.o)
TARGET = main

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
