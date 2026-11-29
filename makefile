CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean

all: main

main: binary-tree/binary_tree.o main.o
	$(CC) $(CFLAGS) -o main binary-tree/binary_tree.o main.o

main.o: main.c binary-tree/binary_tree.h
	$(CC) $(CFLAGS) -c -o main.o main.c

binary-tree/binary_tree.o: binary-tree/binary_tree.c binary-tree/binary_tree.h
	$(CC) $(CFLAGS) -c -o binary-tree/binary_tree.o binary-tree/binary_tree.c

clean:
	rm -f main main.o binary-tree/*.o