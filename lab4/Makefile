CC=gcc
CFLAGS=-O2 -Wall
LDFLAGS=
EXEC=lab4
TEST_EXEC=test

all: $(EXEC) $(TEST_EXEC)

$(EXEC): main.o graph.o heap.o dijkstra.o
	$(CC) $(LDFLAGS) -o $@ $^

$(TEST_EXEC): test.o graph.o heap.o dijkstra.o
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.c graph.h heap.h dijkstra.h
	$(CC) $(CFLAGS) -c $<

test.o: test.c graph.h heap.h dijkstra.h
	$(CC) $(CFLAGS) -c $<

graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c $<

heap.o: heap.c heap.h
	$(CC) $(CFLAGS) -c $<

dijkstra.o: dijkstra.c dijkstra.h graph.h heap.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o $(EXEC) $(TEST_EXEC)
