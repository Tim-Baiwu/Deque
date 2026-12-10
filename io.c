#include <stdio.h> 
#include "sort.h"   

int deque_write(FILE* file, Deque* deque)
{
    Deque temp;
    deque_init(&temp);

    int value;
    int success = 1;
    char* sep = "";

    while (deque_pop_front(deque, &value) != 0) 
    {
        if (deque_push_back(&temp, value) == 0) 
        {
            deque_free(&temp);
            return 0;
        }
    }

    while (deque_pop_front(&temp, &value) != 0) 
    {
        if (deque_push_back(deque, value) == 0) 
        {
            deque_free(&temp);
            return 0;
        }

        if (success != 0) 
        {
            if (fprintf(file, "%s%d", sep, value) < 0) success = 0;
            sep = " ";
        }
    }

    if (success != 0 && fputc('\n', file) == EOF) success = 0;

    return success;
}


int save_result(char* filename, Deque* deque)
{
    FILE* file = fopen(filename, "w");
    if (file == NULL) return 0;

    int success = deque_write(file, deque);

    if (success != 0) success = bubble_sort(deque);

    if (success != 0) success = deque_write(file, deque);

    if (fclose(file) != 0) success = 0;

    return success;
}
