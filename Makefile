CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c apc.c add.c sub.c mul.c div.c
OBJ = $(SRC:.c=.o)

apc: $(OBJ)
	$(CC) $(CFLAGS) -o apc $(OBJ)

%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) apc
