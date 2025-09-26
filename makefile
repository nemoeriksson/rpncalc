CC = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -Wpedantic -g 
OBJ_CMD = $(CC) $(CFLAGS) $< -c

all: calc

calc: main.o stack.o
	$(CC) $(CFLAGS) $^ -o rpncalc

main.o: main.c stack.h
	$(OBJ_CMD)

stack.o: stack.c
	$(OBJ_CMD)

