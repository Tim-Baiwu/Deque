#include <stddef.h>
#include <limits.h>
#include "sorts.h"

int bubble_sort(Deque* deque)
{
    int marker = INT_MAX;
    int held, next, swapped = 1, temp;

    while (swapped != 0)
    {
        swapped = 0;

        if (deque_pop_front(deque, &held) == 0) return 1;

        if (deque_push_back(deque, marker) == 0) return 0;

        while (deque_pop_front(deque, &next) != 0)
        {
            if (next == marker) break;

            if (held > next)
            {
                temp = held;
                held = next;
                next = temp;
                swapped = 1;
            }

            if (deque_push_back(deque, held) == 0) return 0;

            held = next;
        }

        if (deque_push_back(deque, held) == 0) return 0;
    }

    return 1;
}


