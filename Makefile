CC = gcc
CFLAGS = -Wall -Wextra -std=c23 -Iinclude

SRC = src/main.c src/json.c src/vec.c

all:
	$(CC) $(CFLAGS) $(SRC) -o json_parser