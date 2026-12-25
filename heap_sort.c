#include <stddef.h>
#include "sorts.h"
#include "utils.h"


// Обработка одного уровня дерева

int process_level(Deque* deque, Deque* work, Deque* result, int parent, int* swapped)
{
    int previous, left, right, has_right, temp;

    if (deque_pop_back(work, &previous) == 0)
    {
        if (process_level(deque, work, result, previous, swapped) != 0) return 1;
    }

    if (deque_pop_front(deque, &left) != 0) return deque_push_back(result, parent);

    has_right = (deque_pop_front(deque, &right) == 0);

    int* winner = &left;

    if (has_right != 0 && right > left) winner = &right;

    if (*winner > parent)
    {
        temp = parent;
        parent = *winner;
        *winner = temp;

        *swapped = 1;
    }

    if (deque_push_back(work, left) != 0) return 1;

    if (has_right != 0)
    {
        if (deque_push_back(work, right) != 0) return 1;
    }

    return deque_push_back(result, parent);
}


// Один проход по всем уровням дерева

int sift_down(Deque* deque, Deque* work, Deque* result, int* swapped)
{
    int parent, value;

    *swapped = 0;

    if (deque_pop_front(deque, &parent) != 0) return 0;

    do
    {
        if (process_level(deque, work, result, parent, swapped) != 0) return 1;
    }
    while (deque_pop_back(work, &parent) == 0);

    while (deque_pop_front(result, &value) == 0)
    {
        if (deque_push_back(deque, value) != 0) return 1;
    }

    return 0;
}


// Извлечение максимальных элементов

int extract_sorted(Deque* deque, Deque* work, Deque* result)
{
    int maximum, last, swapped;

    if (deque_pop_front(deque, &maximum) != 0) return 0;

    if (deque_pop_back(deque, &last) == 0)
    {
        if (deque_push_front(deque, last) != 0) return 1;

        if (sift_down(deque, work, result, &swapped) != 0) return 1;

        if (extract_sorted(deque, work, result) != 0) return 1;
    }

    return deque_push_back(deque, maximum);
}


// Пирамидальная сортировка

int heap_sort(Deque* deque)
{
    if (deque == NULL) return 1;

    Deque work = {0};
    Deque result = {0};

    int swapped = 1;
    int status = 0;

    while (swapped != 0 && status == 0)
    {
        status = sift_down(deque, &work, &result, &swapped);
    }

    if (status == 0) status = extract_sorted(deque, &work, &result);

    deque_free(&work);
    deque_free(&result);

    return status;
}