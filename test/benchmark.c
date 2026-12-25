#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "deque.h"
#include "sorts.h"
#include "utils.h"
#include "benchmark.h"

#define MAX_SIZE 5500

int measure(Deque* deques, int sort_type, int batch, double* time_ms)
{
    clock_t start, end;

    int status;

    if (sort_type != 1 && sort_type != 2) return 1;

    start = clock();

    if (start == (clock_t)-1) return 1;

    for (int i = 0; i < batch; i++)
    {
        if (sort_type == 1) status = bubble_sort(&deques[i]);
        else status = heap_sort(&deques[i]);

        if (status != 0) return 1;
    }

    end = clock();

    if (end == (clock_t)-1) return 1;

    *time_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

    *time_ms /= batch;

    return 0;
}

int check_result(Deque* bubble, Deque* heap, int count)
{
    int first, second, previous = 0;

    for (int i = 0; i < count; i++)
    {
        if (deque_pop_front(bubble, &first) != 0) return 1;

        if (deque_pop_front(heap, &second) != 0) return 1;

        if (first != second) return 1;

        if (i > 0 && first < previous) return 1;

        previous = first;
    }

    if (deque_pop_front(bubble, NULL) == 0) return 1;

    if (deque_pop_front(heap, NULL) == 0) return 1;

    return 0;
}

int run_experiment(int count, int heap_first, double* bubble_ms, double* heap_ms)
{
    int status = 0;
    int batch;

    if (count < 20) batch = 2000;
    else if (count < 50) batch = 200;
    else if (count < 100) batch = 50;
    else if (count < 200) batch = 10;
    else batch = 1;

    Deque* bubble = calloc(batch, sizeof(Deque));
    Deque* heap = calloc(batch, sizeof(Deque));

    if (bubble == NULL || heap == NULL)
    {
        free(bubble);
        free(heap);

        return 1;
    }

    for (int i = 0; i < batch && status == 0; i++)
    {
        for (int j = 0; j < count; j++)
        {
            int value = rand() % 2001 - 1000;

            if (deque_push_back(&bubble[i], value) != 0 || deque_push_back(&heap[i], value) != 0)
            {
                status = 1;
                break;
            }
        }
    }

    if (status == 0 && heap_first != 0) status = measure(heap, 2, batch, heap_ms);

    if (status == 0) status = measure(bubble, 1, batch, bubble_ms);

    if (status == 0 && heap_first == 0) status = measure(heap, 2, batch, heap_ms);

    for (int i = 0; i < batch && status == 0; i++)
    {
        status = check_result(&bubble[i], &heap[i], count);
    }

    for (int i = 0; i < batch; i++)
    {
        deque_free(&bubble[i]);
        deque_free(&heap[i]);
    }

    free(bubble);
    free(heap);

    return status;
}

int run_benchmark(char* filename)
{
    double bubble_ms, heap_ms;

    int status = 0;

    if (filename == NULL) return 1;

    setlocale(LC_NUMERIC, "C");

    srand(42);

    FILE* file = fopen(filename, "w");

    if (file == NULL)
    {
        perror(filename);
        return 1;
    }

    if (fprintf(file, "n,trial,bubble_ms,heap_ms\n") < 0) status = 1;

    int count = 4;

    while (count <= MAX_SIZE && status == 0)
    {
        int repeats, step;

        if (count < 200)
        {
            repeats = 20;
            step = 4;
        }
        else if (count < 500)
        {
            repeats = 20;
            step = 50;
        }
        else
        {
            repeats = 6;
            step = 500;
        }

        printf("n = %d, repeats = %d\n", count, repeats);

        for (int i = 0; i < repeats; i++)
        {
            status = run_experiment(count, i % 2, &bubble_ms, &heap_ms);

            if (status != 0) break;

            if (fprintf(file, "%d,%d,%.9f,%.9f\n", count, i + 1, bubble_ms, heap_ms) < 0)
            {
                status = 1;
                break;
            }
        }

        count += step;
    }

    if (fclose(file) != 0) status = 1;

    if (status != 0) fprintf(stderr, "Бенчмарк провалился.\n");
    else printf("Сохранено: %s\n", filename);

    return status;
}