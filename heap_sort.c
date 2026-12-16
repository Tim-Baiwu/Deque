#include <stddef.h>
#include "sorts.h"

int one_deque_error(Deque* deque)
{
    deque_free(deque);
    return 0;
}

int two_deques_error(Deque* deque1, Deque* deque2)
{
    deque_free(deque1);
    deque_free(deque2);
    return 0;
}

int restore(Deque* source, Deque* destination)
{
    int value;

    while (deque_pop_back(source, &value) != 0)
    {
        if (deque_push_front(destination, value) == 0) return 0;
    }

    return 1;
}

int move_gap(Deque* deque, Deque* source, Deque* between)
{
    Deque temp = {0};

    int value, element;

    while (deque_pop_front(source, &value) != 0)
    {
        if (deque_push_back(&temp, value) == 0) return one_deque_error(&temp);

        if (deque_pop_front(deque, &element) == 0) break;

        if (deque_push_back(between, element) == 0) return one_deque_error(&temp);
    }

    if (restore(&temp, source) == 0) return one_deque_error(&temp);

    return 1;
}

int heapify(Deque* deque, Deque* before, Deque* path, int current)
{
    Deque between = {0};

    int left;
    int right;
    int value;

    int has_left;
    int has_right = 0;
    int largest = 0;

    if (move_gap(deque, before, &between) == 0) return one_deque_error(&between);

    if (move_gap(deque, path, &between) == 0) return one_deque_error(&between);

    has_left = deque_pop_front(deque, &left);

    if (has_left != 0) has_right = deque_pop_front(deque, &right);

    if (has_left != 0 && left > current) largest = 1;

    if (has_right != 0 && right > current && right > left) largest = 2;

    if (largest == 0)
    {
        if (has_right != 0)
        {
            if (deque_push_front(deque, right) == 0) return one_deque_error(&between);
        }

        if (has_left != 0)
        {
            if (deque_push_front(deque, left) == 0) return one_deque_error(&between);
        }

        if (restore(&between, deque) == 0) return one_deque_error(&between);

        if (deque_push_front(deque, current) == 0) return one_deque_error(&between);

        if (restore(path, deque) == 0) return one_deque_error(&between);

        return 1;
    }

    if (largest == 1)
    {
        if (deque_push_back(path, left) == 0) return one_deque_error(&between);
    }
    else
    {
        if (deque_push_back(path, right) == 0) return one_deque_error(&between);
    }

    while (deque_pop_front(&between, &value) != 0)
    {
        if (deque_push_back(path, value) == 0) return one_deque_error(&between);
    }

    if (largest == 1)
    {
        if (has_right != 0)
        {
            if (deque_push_front(deque, right) == 0) return one_deque_error(&between);
        }
    }
    else
    {
        if (deque_push_back(path, left) == 0) return one_deque_error(&between);
    }

    return heapify(deque, before, path, current);
}

int sift_down(Deque* deque, Deque* before)
{
    Deque path = {0};
    int current, result;

    if (deque_pop_front(deque, &current) == 0) return 1;

    result = heapify(deque, before, &path, current);

    deque_free(&path);

    return result;
}

int build_heap(Deque *deque)
{
    Deque before = {0};
    Deque leaves = {0};

    int value;

    while (deque_pop_back(deque, &value) != 0)
    {
        if (deque_push_front(&leaves, value) == 0) return two_deques_error(&before, &leaves);

        if (deque_pop_front(deque, &value) == 0) break;

        if (deque_push_back(&before, value) == 0) return two_deques_error(&before, &leaves);
    }

    if (restore(&leaves, deque) == 0) return two_deques_error(&before, &leaves);

    while (deque_pop_back(&before, &value) != 0)
    {
        if (deque_push_front(deque, value) == 0) return two_deques_error(&before, &leaves);

        if (sift_down(deque, &before) == 0) return two_deques_error(&before, &leaves);
    }

    return 1;
}

int heap_sort(Deque *deque)
{
    if (deque == NULL) return 0;

    Deque sorted = {0};
    Deque before = {0};

    int maximum, last;

    if (build_heap(deque) == 0) return 0;

    while (deque_pop_front(deque, &maximum) != 0)
    {
        if (deque_push_front(&sorted, maximum) == 0) return two_deques_error(&sorted, &before);

        if (deque_pop_back(deque, &last) != 0)
        {
            if (deque_push_front(deque, last) == 0) return two_deques_error(&sorted, &before);

            if (sift_down(deque, &before) == 0) return two_deques_error(&sorted, &before);
        }
    }

    if (restore(&sorted, deque) == 0) return two_deques_error(&sorted, &before);

    return 1;
}