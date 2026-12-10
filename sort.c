#include "sort.h"

int bubble_sort(Deque* deque, int count)
{
    int swapped, held, next;
    if (count < 2) return 1;

    do 
    {
        swapped = 0;
        if (deque_pop_front(deque, &held) == 0) return 0;

        for (int i = 1; i < count; i++) 
        {
            if (deque_pop_front(deque, &next) == 0) return 0;

            if (held > next) 
            {
                if (deque_push_back(deque, next) == 0) return 0;
                swapped = 1;
            } else 
            {
                if (deque_push_back(deque, held) == 0) return 0;
                held = next;
            }
        }

        if (deque_push_back(deque, held) == 0) return 0;

    } while (swapped != 0);

    return 1;
}