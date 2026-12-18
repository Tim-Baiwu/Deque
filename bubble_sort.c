#include <stddef.h>
#include "sorts.h"

int bubble_pass(Deque* deque, int held, int* swapped)
{
    int next, temp;

    if (deque_pop_front(deque, &next) == 0)
    {
        if (held > next)
        {
            temp = held;
            held = next;
            next = temp;

            *swapped = 1;
        }

        if (bubble_pass(deque, next, swapped) != 0) return 1;
    }

    return deque_push_front(deque, held);
}

int bubble_sort(Deque* deque)
{
    if (deque == NULL) return 1;

    int held, swapped = 1;

    while (swapped != 0)
    {
        swapped = 0;

        if (deque_pop_front(deque, &held) != 0) return 0;

        if (bubble_pass(deque, held, &swapped) != 0) return 1;
    }

    return 0;
}