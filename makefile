.PHONY: run benchmark graphs clean

main.exe: main.o io.o deque.o bubble_sort.o heap_sort.o
	gcc main.o io.o deque.o bubble_sort.o heap_sort.o -o main.exe

test/benchmark.exe: test/benchmark.o bubble_sort.o heap_sort.o deque.o
	gcc test/benchmark.o bubble_sort.o heap_sort.o deque.o -o test/benchmark.exe

main.o: main.c deque.h io.h
	gcc -Wall -Wextra -c main.c -o main.o

io.o: io.c io.h deque.h sorts.h
	gcc -Wall -Wextra -c io.c -o io.o

deque.o: deque.c deque.h
	gcc -Wall -Wextra -c deque.c -o deque.o

bubble_sort.o: bubble_sort.c sorts.h deque.h
	gcc -Wall -Wextra -c bubble_sort.c -o bubble_sort.o

heap_sort.o: heap_sort.c sorts.h deque.h
	gcc -Wall -Wextra -c heap_sort.c -o heap_sort.o

test/benchmark.o: test/benchmark.c deque.h sorts.h
	gcc -Wall -Wextra -I. -c test/benchmark.c -o test/benchmark.o

run: main.exe
	.\main.exe

benchmark: test/benchmark.exe
	cd test && .\benchmark.exe

graphs: test/plot.py test/benchmark.csv
	.venv\Scripts\python.exe test\plot.py

clean:
	del /Q main.o io.o deque.o bubble_sort.o heap_sort.o test\benchmark.o main.exe test\benchmark.exe 2>nul