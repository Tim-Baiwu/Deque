#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "deque.h"
#include "sorts.h"

#define MIN_SIZE 100
#define MAX_SIZE 6400
#define REPEATS 5

int two_deques_error(Deque* deque1, Deque* deque2)
{
    deque_free(deque1);
    deque_free(deque2);
    return 0;
}

int fill_deques(Deque* bubble_deque, Deque* heap_deque, int count)
{
    int value;

    for (int i = 0; i < count; i++)
    {
        value = rand() % 2001 - 1000;

        if (deque_push_back(bubble_deque, value) == 0)
        {
            return 0;
        }

        if (deque_push_back(heap_deque, value) == 0)
        {
            return 0;
        }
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
        two_deques_error(&bubble_deque, &heap_deque);
    }

    start = clock();

    success = bubble_sort(&bubble_deque);

    end = clock();

    if (success == 0)
    {
        printf("Ошибка пузырьковой сортировки.\n");
        two_deques_error(&bubble_deque, &heap_deque);
    }

    if (start == (clock_t)-1 || end == (clock_t)-1)
    {
        printf("Ошибка таймера.\n");
        two_deques_error(&bubble_deque, &heap_deque);
    }

    *bubble_time = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

    start = clock();

    success = heap_sort(&heap_deque);

    end = clock();

    if (success == 0)
    {
        printf("Ошибка пирамидальной сортировки.\n");
        two_deques_error(&bubble_deque, &heap_deque);
    }

    if (start == (clock_t)-1 || end == (clock_t)-1)
    {
        printf("Ошибка таймера.\n");
        two_deques_error(&bubble_deque, &heap_deque);
    }

    *heap_time = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

    // if (check_results(&bubble_deque, &heap_deque) == 0)
    // {
    //     printf("Incorrect sorting result\n");
    //     two_deques_error(&bubble_deque, &heap_deque);
    // }

    deque_free(&bubble_deque);
    deque_free(&heap_deque);

    return 1;
}

int main(void)
{
    setlocale(LC_ALL, "");
    srand(42);

    for (int count = MIN_SIZE; count <= MAX_SIZE; count *= 2)
    {
        double bubble_sum = 0.0, heap_sum = 0.0;

        for (int i = 0; i < REPEATS; i++)
        {
            double bubble_time, heap_time;

            if (run_experiment(count, &bubble_time, &heap_time) == 0) return 1;

            bubble_sum += bubble_time;
            heap_sum += heap_time;
        }

        double bubble_average = bubble_sum / REPEATS;
        double heap_average = heap_sum / REPEATS;

        printf("Элементы: %d\n", count);
        printf("Пузырьковая сортировка: %.3f мс\n", bubble_average);
        printf("Пирамидальная сортировка: %.3f мс\n\n", heap_average);
    }

    return 0;
}