#include <stdio.h>
#include <stdlib.h>
#include "deque.h"

void deque_init(Deque* deque)
{
    deque->head = NULL;
    deque->tail = NULL;
}

int deque_push_back(Deque* deque, int value)
{
    Node* node = calloc(1, sizeof(node));

    if (node == NULL) return 0;

    node->value = value;
    node->prev = deque->tail;
    node->next = NULL;

    if (deque->tail == NULL) deque->head = node;
    else deque->tail->next = node;

    deque->tail = node;

    return 1;
}

int deque_push_front(Deque* deque, int value)
{
    Node* node = calloc(1, sizeof node);
    if (node == NULL) return 0;

    node->value = value;
    node->prev = NULL;
    node->next = deque->head;

    if (deque->head == NULL) deque->tail = node;
    else deque->head->prev = node;

    deque->head = node;

    return 1;
}

int deque_pop_front(Deque* deque, int* value)
{
    Node* first = deque->head;
    if (first == NULL) return 0;

    if (value != NULL) value = first->value;

    deque->head = first->next;

    if (deque->head != NULL) deque->head->prev = NULL;
    else deque->tail = NULL;

    free(first);

    return 1;
}

int deque_pop_back(Deque* deque, int* value)
{
    Node* last = deque->tail;
    if (last == NULL) return 0;

    if (value != NULL) value = last->value;

    deque->tail = last->prev;

    if (deque->tail != NULL) deque->tail->next = NULL;
    else deque->head = NULL;

    free(last);

    return 1;
}

void deque_free(Deque* deque)
{
    while (deque_pop_front(deque, NULL)) {};
}

void deque_print(Deque* deque)
{
    Node* current = deque->head;

    while (current != NULL) 
    {
        printf("%d", current->value);

        if (current->next != NULL) printf(" ");
        current = current->next;
    }

    printf("\n");
}