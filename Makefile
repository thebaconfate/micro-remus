CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c99 -I src/include -g -MMD -MP
SRC = main.c $(shell find src -name '*.c')
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)
TARGET = main

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP) $(TARGET)

.PHONY: all clean

-include $(DEP)
