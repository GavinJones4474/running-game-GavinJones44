CC=gcc
CFLAGS=-c -Wall

all: rgame

rgame: rgame.o
	$(CC) rgame.o -o rgame

rgame.o: main.c
	$(CC) $(CFLAGS) main.c -o rgame.o

clean:
	rm -f *.o rgame
