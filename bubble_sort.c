#include <stddef.h>
#include <limits.h>
#include "sorts.h"

// реализация с маркером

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

// реализация с временным дэком

// int bubble_sort(Deque* deque)
// {
//     if (deque == NULL) return 0;

//     Deque temp = {0};

//     int held, next, swapped = 1, value;

//     while (swapped != 0)
//     {
//         swapped = 0;

//         if (deque_pop_front(deque, &held) == 0) return 1;

//         while (deque_pop_front(deque, &next) != 0)
//         {
//             if (held > next)
//             {
//                 value = held;
//                 held = next;
//                 next = value;

//                 swapped = 1;
//             }

//             if (deque_push_back(&temp, held) == 0)
//             {
//                 deque_free(&temp);
//                 return 0;
//             }

//             held = next;
//         }

//         if (deque_push_back(deque, held) == 0)
//         {
//             deque_free(&temp);
//             return 0;
//         }

//         while (deque_pop_back(&temp, &next) != 0)
//         {
//             if (deque_push_front(deque, next) == 0)
//             {
//                 deque_free(&temp);
//                 return 0;
//             }
//         }
//     }

//     return 1;
// }
