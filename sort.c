#include <stdlib.h>
#include "sort.h"

int bubble_pass(Deque *deque)
{
    int swapped = 0, temp = 0;
    Node *current = deque->head;

    while (current != NULL && current->next != NULL) 
    {
        Node *right = current->next;

        if (current->value > right->value) 
        {
            temp = current->value;
            current->value = right->value;
            right->value = temp;
            swapped = 1;
        }

        current = right;
    }

    return swapped;
}

void bubble_sort(Deque *deque)
{
    while (bubble_pass(deque)) {};
}