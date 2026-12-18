#include "stdlib.h"
#include "deque.h"

void deque_free(Deque* deque)
{
    while (deque_pop_front(deque, NULL) == 0) {};
}