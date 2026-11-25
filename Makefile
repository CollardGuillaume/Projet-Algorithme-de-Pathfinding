# Variables
CC = gcc
CFLAGS = -o
TARGET = pathfinding
SRC = $(wildcard *.c)

all:
	$(CC) $(CFLAGS) $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

re: clean all
