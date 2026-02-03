CC=gcc
CFLAGS=-Wall -g -pthread

all: p3

p3: p3.o
	$(CC) $(CFLAGS) -o p3 p3.o

p3.o: p3.c
	$(CC) $(CFLAGS) -c p3.c

clean:
	rm -f p3 *.o
