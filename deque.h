#ifndef DEQUE_H
#define DEQUE_H

typedef struct Node
{
    int value;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct
{
    Node* head;
    Node* tail;
} Deque;

void deque_init(Deque* deque);
void deque_free(Deque* deque);

int deque_push_back(Deque* deque, int value);
int deque_push_front(Deque* deque, int value);
int deque_pop_back(Deque* deque, int* value);
int deque_pop_front(Deque* deque, int* value);

void deque_print(Deque* deque);

#endif