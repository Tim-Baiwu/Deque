#include <stdio.h> 
#include "sort.h"   

int deque_write(FILE* file, Deque* deque, int count)
{
    int success = 1, value;

    for (int i = 0; i < count; i++) 
    {
        if (deque_pop_front(deque, &value) == 0) return 0;

        if (deque_push_back(deque, value) == 0) return 0;

        if (success != 0) 
        {
            if (fprintf(file, "%d", value) < 0) 
            {
                success = 0;
            } else if (i + 1 < count && fputc(' ', file) == EOF) 
            {
                success = 0;
            }
            
        }
    }

    if (success != 0 && fputc('\n', file) == EOF) success = 0;

    return success;
}


int save_result(char* filename, Deque* deque, int count)
{
    FILE* file = fopen(filename, "w");
    if (file == NULL) return 0;

    int success = deque_write(file, deque, count);

    if (success != 0) success = bubble_sort(deque, count);

    if (success != 0) success = deque_write(file, deque, count);

    if (fclose(file) != 0) success = 0;

    return success;
}
