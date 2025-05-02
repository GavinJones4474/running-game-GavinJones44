CC=gcc
CFLAGS=-c -Wall
LDFLAGS=-pthread

all: rgame

rgame: rgame.o
	$(CC) rgame.o -o rgame $(LDFLAGS)

rgame.o: main.c
	$(CC) $(CFLAGS) main.c -o rgame.o

clean:
	rm -f *.o rgame
