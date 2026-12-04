#include <stdio.h>
#include <locale.h>
#include "deque.h"
#include "io.h"

int main()
{
    setlocale(LC_ALL, "");

    Deque deque;
    deque_init(&deque);

    if (deque_push_back(&deque, 3) == 0 ||
        deque_push_back(&deque, 2) == 0 ||
        deque_push_back(&deque, 1) == 0) 
    {
        deque_free(&deque);
        return 1;
    }

    int success = save_result("result.txt", &deque);
    deque_free(&deque);

    if (success == 0) 
    {
        printf("Ошибка записи результата.\n");
        return 1;
    }

    printf("Результат записан.\n");
    return 0;
}