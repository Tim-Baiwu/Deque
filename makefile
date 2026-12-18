.PHONY: run benchmark graphs clean

main.exe: main.o io.o deque.o bubble_sort.o heap_sort.o utils.o test/benchmark.o
	gcc main.o io.o deque.o bubble_sort.o heap_sort.o utils.o test/benchmark.o -o main.exe

main.o: main.c deque.h io.h utils.h test/benchmark.h
	gcc -c main.c -o main.o

io.o: io.c io.h deque.h sorts.h utils.h
	gcc -c io.c -o io.o

deque.o: deque.c deque.h
	gcc -c deque.c -o deque.o

bubble_sort.o: bubble_sort.c sorts.h deque.h
	gcc -c bubble_sort.c -o bubble_sort.o

heap_sort.o: heap_sort.c sorts.h deque.h utils.h
	gcc -c heap_sort.c -o heap_sort.o

utils.o: utils.c deque.h
	gcc -c utils.c -o utils.o

test/benchmark.o: test/benchmark.c test/benchmark.h deque.h sorts.h utils.h
	gcc -I. -c test/benchmark.c -o test/benchmark.o

run: main.exe
	.\main.exe

benchmark: main.exe
	.\main.exe --benchmark

graphs: test/plot.py test/benchmark.csv
	.venv\Scripts\python.exe test\plot.py

clean:
	del /Q main.o io.o deque.o bubble_sort.o heap_sort.o utils.o test\benchmark.o main.exe 2>nul