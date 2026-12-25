#include <stddef.h>
#include "sorts.h"
#include "utils.h"

int bubble_pass(Deque* deque, Deque* temp, int* swapped)
{
    int held, next, value;

    *swapped = 0;

    if (deque_pop_front(deque, &held) != 0) return 0;

    while (deque_pop_front(deque, &next) == 0)
    {
        if (held > next)
        {
            if (deque_push_back(temp, next) != 0) return 1;

            *swapped = 1;
        }
        else
        {
            if (deque_push_back(temp, held) != 0) return 1;

            held = next;
        }
    }

    if (deque_push_back(temp, held) != 0) return 1;

    while (deque_pop_front(temp, &value) == 0)
    {
        if (deque_push_back(deque, value) != 0) return 1;
    }

    return 0;
}

int bubble_sort(Deque* deque)
{
    if (deque == NULL) return 1;

    Deque temp = {0};

    int swapped = 1;
    int status = 0;

    while (swapped != 0 && status == 0) status = bubble_pass(deque, &temp, &swapped);

    deque_free(&temp);

    return status;
}