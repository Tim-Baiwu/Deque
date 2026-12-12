#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "deque.h"
#include "io.h"

int main()
{
    setlocale(LC_ALL, "");
    
    char* line;
    int success, parsed;
    Deque deque;

    printf("Введите целые числа через пробел:\n");

    line = read_line(stdin);
    if (line == NULL) 
    {
        printf("Не удалось получить строку.\n");
        return 1;
    }

    deque_init(&deque);

    parsed = parse_line(line, &deque);
    free(line);

    if (parsed == 0)
    {
        printf("Не удалось разобрать ряд чисел.\n");
        return 1;
    }

    success = save_result("result.txt", &deque);
    deque_free(&deque);

    if (success == 0) 
    {
        printf("Не удалось сохранить результат.\n");
        return 1;
    }

    printf("Результат записан.\n");
    return 0;
}