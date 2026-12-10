#include <stdio.h>
#include <locale.h>
#include "deque.h"
#include "io.h"

int main()
{
    setlocale(LC_ALL, "");
    Deque deque;
    int count = 0;
    int numbers[] = {3, 2, 1};

    deque_init(&deque);
    
    for (int i = 0; i < 3; i++)
    {
        if (deque_push_back(&deque, numbers[i]) == 0) 
        {
           deque_free(&deque);
           return 1;
        }
        count++;
    }

    int success = save_result("result.txt", &deque, count);
    deque_free(&deque);

    if (success == 0) 
    {
        printf("Не удалось сохранить результат.\n");
        return 1;
    }

    printf("Результат записан.\n");
    return 0;
}