#include <stdio.h>
#include <stdlib.h>
#include "deque.h"

void deque_init(Deque *deque)
{
    deque->head = NULL;
    deque->tail = NULL;
    deque->size = 0;
}

int deque_push_back(Deque *deque, int value)
{
    Node *node = calloc(1, sizeof *node);

    if (node == NULL) return 0;

    node->value = value;
    node->prev = deque->tail;
    node->next = NULL;

    if (deque->tail == NULL) deque->head = node;
    else deque->tail->next = node;

    deque->tail = node;
    deque->size++;

    return 1;
}

int deque_push_front(Deque *deque, int value)
{
    Node *node = calloc(1, sizeof *node);
    if (node == NULL) return 0;

    node->value = value;
    node->prev = NULL;
    node->next = deque->head;

    if (deque->head == NULL) deque->tail = node;
    else deque->head->prev = node;

    deque->head = node;
    deque->size++;

    return 1;
}

int deque_pop_front(Deque *deque, int *value)
{
    Node *first = deque->head;
    if (first == NULL) return 0;

    if (value != NULL) *value = first->value;

    deque->head = first->next;

    if (deque->head != NULL) deque->head->prev = NULL;
    else deque->tail = NULL;

    free(first);
    deque->size--;

    return 1;
}

int deque_pop_back(Deque *deque, int *value)
{
    Node *last = deque->tail;
    if (last == NULL) return 0;

    if (value != NULL)  *value = last->value;

    deque->tail = last->prev;

    if (deque->tail != NULL) deque->tail->next = NULL;
    else deque->head = NULL;

    free(last);
    deque->size--;

    return 1;
}

void deque_free(Deque *deque)
{
    while (deque_pop_front(deque, NULL)) {};
}

void deque_print(Deque *deque)
{
    Node *current = deque->head;

    while (current != NULL) 
    {
        printf("%d", current->value);

        if (current->next != NULL) printf(" ");
        current = current->next;
    }

    printf("\n");
}

Node *deque_get_node(Deque *deque, int index)
{
    if (index < 0 || index >= deque->size) return NULL;

    Node *current = deque->head;

    for (int i = 0; i < index; i++) current = current->next;

    return current;
}

int deque_set(Deque *deque, int index, int value)
{
    Node *node = deque_get_node(deque, index);

    if (node == NULL) return 0;

    node->value = value;

    return 1;
}

int deque_insert(Deque *deque, int index, int value)
{
    if (index < 0 || index > deque->size) return 0;

    if (index == 0) return deque_push_front(deque, value);

    if (index == deque->size) return deque_push_back(deque, value);

    Node *right = deque_get_node(deque, index);
    Node *left = right->prev;

    Node *node = calloc(1, sizeof *node);
    if (node == NULL) return 0;

    node->value = value;
    node->prev = left;
    node->next = right;

    left->next = node;
    right->prev = node;

    deque->size++;

    return 1;
}

int deque_remove(Deque *deque, int index)
{
    if (index < 0 || index >= deque->size) return 0;

    if (index == 0) return deque_pop_front(deque, NULL);

    if (index == deque->size - 1) return deque_pop_back(deque, NULL);

    Node *node = deque_get_node(deque, index);
    Node *left = node->prev;
    Node *right = node->next;

    left->next = right;
    right->prev = left;

    free(node);
    deque->size--;

    return 1;
}