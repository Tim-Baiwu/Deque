#include <stddef.h>
#include "sorts.h"

// Разделение родителей и листьев

int split_half(Deque* deque, Deque* before, Deque* next)
{
    int value;

    while (deque_pop_back(deque, &value) == 0)
    {
        if (deque_push_front(next, value) != 0) return 1;

        if (deque_pop_front(deque, &value) != 0) break;

        if (deque_push_back(before, value) != 0) return 1;
    }

    while (deque_pop_back(next, &value) == 0)
    {
        if (deque_push_front(deque, value) != 0) return 1;
    }

    return 0;
}


// Просеивание элемента вниз

int sift_down(Deque* deque, Deque* before, Deque* next, int* current)
{
    int value, element;
    int left, right, has_right;

    // Поиск потомков

    if (deque_pop_front(before, &value) == 0)
    {
        if (deque_pop_front(deque, &element) == 0)
        {
            if (deque_push_back(next, value) != 0) return 1;

            if (deque_push_back(next, element) != 0) return 1;

            if (sift_down(deque, before, next, current) != 0)
                return 1;

            if (deque_pop_back(next, &element) != 0) return 1;

            if (deque_pop_back(next, &value) != 0) return 1;

            if (deque_push_front(deque, element) != 0) return 1;
        }

        return deque_push_front(before, value);
    }

    // Извлечение потомков

    if (deque_pop_front(deque, &left) != 0) return 0;

    has_right = (deque_pop_front(deque, &right) == 0);

    // Выбор большего потомка

    int go_right = has_right != 0 && right > left;
    int winner = left;

    if (go_right != 0) winner = right;

    // Родитель находится на правильном месте

    if (winner <= *current)
    {
        if (has_right != 0 && deque_push_front(deque, right) != 0) return 1;

        return deque_push_front(deque, left);
    }

    // Подготовка к переходу на следующий уровень

    if (deque_push_back(next, winner) != 0) return 1;

    if (go_right != 0)
    {
        if (deque_push_back(next, left) != 0) return 1;
    }
    else if (has_right != 0)
    {
        if (deque_push_front(deque, right) != 0) return 1;
    }

    // Рекурсивный спуск

    if (sift_down(deque, next, before, current) != 0)
        return 1;

    // Восстановление элементов

    if (deque_push_front(deque, *current) != 0) return 1;

    if (go_right != 0)
    {
        if (deque_pop_back(next, &left) != 0) return 1;

        if (deque_push_front(deque, left) != 0) return 1;
    }

    return deque_pop_back(next, current);
}


// Построение максимальной кучи

int build_heap(Deque* deque, Deque* before, Deque* next)
{
    int current;

    if (split_half(deque, before, next) != 0) return 1;

    while (deque_pop_back(before, &current) == 0)
    {
        if (sift_down(deque, before, next, &current) != 0)
            return 1;

        if (deque_push_front(deque, current) != 0) return 1;
    }

    return 0;
}


// Извлечение максимальных элементов

int extract_sorted(Deque* deque, Deque* before, Deque* next)
{
    int maximum, last;

    if (deque_pop_front(deque, &maximum) != 0) return 0;

    if (deque_pop_back(deque, &last) == 0)
    {
        if (sift_down(deque, before, next, &last) != 0)
            return 1;

        if (deque_push_front(deque, last) != 0) return 1;

        if (extract_sorted(deque, before, next) != 0)
            return 1;
    }

    return deque_push_back(deque, maximum);
}


// Пирамидальная сортировка

int heap_sort(Deque* deque)
{
    if (deque == NULL) return 1;

    Deque before = {0};
    Deque next = {0};

    int result = build_heap(deque, &before, &next);

    if (result == 0)
    {
        result = extract_sorted(deque, &before, &next);
    }

    deque_free(&before);
    deque_free(&next);

    return result;
}