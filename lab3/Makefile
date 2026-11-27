CC=gcc
CFLAGS=-O2 -Wall
LDFLAGS=

all: lab3 test

lab3: main.o minheap.o fibheap.o
	$(CC) $(LDFLAGS) -o $@ $^

test: test.o minheap.o fibheap.o
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.c minheap.h fibheap.h
	$(CC) $(CFLAGS) -c $<

test.o: test.c minheap.h fibheap.h
	$(CC) $(CFLAGS) -c $<

minheap.o: minheap.c minheap.h
	$(CC) $(CFLAGS) -c $<

fibheap.o: fibheap.c fibheap.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o lab3 test
