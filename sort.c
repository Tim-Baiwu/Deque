#include "sort.h"

int bubble_sort(Deque* deque)
{
    Deque temp;
    deque_init(&temp);

    int swapped, held, next, smaller, value;

    do 
    {
        swapped = 0;
        if (deque_pop_front(deque, &held) == 0) return 1;

        while (deque_pop_front(deque, &next) != 0) 
        {
            if (held > next) 
            {
                smaller = next;
                swapped = 1;
            } else 
            {
                smaller = held;
                held = next;
            }

            if (deque_push_back(&temp, smaller) == 0) 
            {
                deque_free(&temp);
                return 0;
            }
        }

        if (deque_push_back(&temp, held) == 0) 
        {
            deque_free(&temp);
            return 0;
        }

        while (deque_pop_front(&temp, &value) != 0) 
        {
            if (deque_push_back(deque, value) == 0) 
            {
                deque_free(&temp);
                return 0;
            }
        }
    } while (swapped != 0);

    return 1;
}