#include <stdio.h> 
#include "io.h"
#include "sort.h"   

int deque_write(FILE *file, Deque *deque)
{
    Node *current = deque->head;

    while (current != NULL) 
    {
        if (fprintf(file, "%d", current->value) < 0) return 0;

        if (current->next != NULL) 
        {
            if (fputc(' ', file) == EOF) return 0;
        }

        current = current->next;
    }

    if (fputc('\n', file) == EOF) return 0;

    return 1;
}


int save_result(char *filename, Deque *deque)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) return 0;

    int success = deque_write(file, deque);

    if (success) 
    {
        bubble_sort(deque);
        success = deque_write(file, deque);
    }

    if (fclose(file) != 0) success = 0;

    return success;
}
