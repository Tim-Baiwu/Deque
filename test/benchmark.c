#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "deque.h"
#include "sorts.h"
#include "benchmark.h"

#define MIN_SIZE 500
#define MAX_SIZE 10000
#define STEP 1000
#define REPEATS 5

int fill_deques(Deque* bubble_deque, Deque* heap_deque, int count)
{
    int value;

    for (int i = 0; i < count; i++)
    {
        value = (int)(((float)rand()/(float)RAND_MAX)*2000.0f - 1000.0f);
        // value = rand() % 2001 - 1000;

        if (deque_push_back(bubble_deque, value) == 0) return 0;

        if (deque_push_back(heap_deque, value) == 0) return 0;
    }

    return 1;
}

int run_experiment(int count, double* bubble_time, double* heap_time)
{
    Deque bubble_deque = {0};
    Deque heap_deque = {0};

    clock_t start, end;
    int success;

    if (fill_deques(&bubble_deque, &heap_deque, count) == 0)
    {
        printf("Ошибка выделения памяти.\n");
        deque_free(&bubble_deque);
        deque_free(&heap_deque);
        return 0;
    }

    start = clock();

    success = bubble_sort(&bubble_deque);

    end = clock();

    if (success == 0)
    {
        printf("Ошибка пузырьковой сортировки.\n");
        deque_free(&bubble_deque);
        deque_free(&heap_deque);
        return 0;
    }

    if (start == (clock_t)-1 || end == (clock_t)-1)
    {
        printf("Ошибка таймера.\n");
        deque_free(&bubble_deque);
        deque_free(&heap_deque);
        return 0;
    }

    *bubble_time = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

    start = clock();

    success = heap_sort(&heap_deque);

    end = clock();

    if (success == 0)
    {
        printf("Ошибка пирамидальной сортировки.\n");
        deque_free(&bubble_deque);
        deque_free(&heap_deque);
        return 0;
    }

    if (start == (clock_t)-1 || end == (clock_t)-1)
    {
        printf("Ошибка таймера.\n");
        deque_free(&bubble_deque);
        deque_free(&heap_deque);
        return 0;
    }

    *heap_time = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

    deque_free(&bubble_deque);
    deque_free(&heap_deque);

    return 1;
}

int run_benchmark(char* filename)
{
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

    // srand((unsigned int)time(NULL));
    srand(42);

    FILE* file = fopen(filename, "w");
    double bubble_sum, heap_sum, bubble_time, heap_time, bubble_average, heap_average;

    if (file == NULL)
    {
        printf("Ошибка чтения файла для записи.");
        return 1;
    }

    if (fprintf(file, "n,bubble_ms,heap_ms\n") < 0)
    {
        printf("Ошибка записи заголовка.\n");

        if (fclose(file) == EOF) printf("Ошибка закрытия файла.\n");
        return 1;
    }

    for (int count = MIN_SIZE; count <= MAX_SIZE; count += STEP)
    {
        bubble_sum = 0.0;
        heap_sum = 0.0;

        for (int i = 0; i < REPEATS; i++)
        {
            if (run_experiment(count, &bubble_time, &heap_time) == 0)
            {
                if (fclose(file) == EOF) printf("Ошибка закрытия файла.\n");
                return 1;
            }

            bubble_sum += bubble_time;
            heap_sum += heap_time;
        }

        bubble_average = bubble_sum / REPEATS;
        heap_average = heap_sum / REPEATS;

        printf("Элементы: %d\n", count);
        printf("Пузырьковая сортировка: %.3f мс\n", bubble_average);
        printf("Пирамидальная: %.3f мс\n\n", heap_average);

        if (fprintf(file, "%d,%.6f,%.6f\n", count, bubble_average, heap_average) < 0)
        {
            printf("Ошибка записи файла.\n");

            if (fclose(file) == EOF) printf("Ошибка закрытия файла.\n");
            return 1;
        }
    }

    if (fclose(file) == EOF)
    {
        printf("Ошибка закрытия файла\n");
        return 1;
    }

    printf("Результаты сохранены в %s\n", filename);

    return 0;   
}