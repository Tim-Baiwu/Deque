#include <stdio.h>
#include <limits.h>
#include "io.h"
#include "sorts.h"
#include "utils.h"

int read_choice(int* choice, int min, int max)
{
    int ch;
    int value = 0;
    int has_digit = 0;
    int error = 0;

    while ((ch = getchar()) != '\n')
    {
        if (ch >= '0' + min && ch <= '0' + max && has_digit == 0)
        {
            value = ch - '0';
            has_digit = 1;
        }
        else error = 1;
    }

    if (ferror(stdin)) return 1;

    if (error != 0 || has_digit == 0) return 1;

    *choice = value;

    return 0;
}

int read_deque(Deque* deque)
{
    if (deque == NULL) return 1;

    int ch;
    int sign = 1;
    int has_sign = 0;
    int has_digit = 0;
    int has_number = 0;
    int error = 0;

    long long number = 0;

    do
    {
        ch = getchar();

        if (ch >= '0' && ch <= '9')
        {
            int digit = ch - '0';
            long long limit = INT_MAX;

            if (sign == -1) limit = -(long long)INT_MIN;

            if (number > (limit - digit) / 10) error = 1;
            else number = number * 10 + digit;

            has_digit = 1;
        }
        else if (ch == '-' || ch == '+')
        {
            if (has_sign != 0 || has_digit != 0) error = 1;

            if (ch == '-') sign = -1;

            has_sign = 1;
        }
        else if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == EOF)
        {
            if (has_sign != 0 && has_digit == 0) error = 1;

            if (has_digit != 0 && error == 0)
            {
                if (deque_push_back(deque, (int)(sign * number)) != 0) error = 1;
                else has_number = 1;
            }

            number = 0;
            sign = 1;
            has_sign = 0;
            has_digit = 0;
        }
        else error = 1;

    } while (ch != '\n');

    if (error != 0 || has_number == 0 || ferror(stdin))
    {
        deque_free(deque);
        return 1;
    }

    return 0;
}

int deque_write(FILE* file, Deque* deque)
{
    Deque temp = {0};

    int value;
    int status = 0;
    int first = 1;

    while (deque_pop_front(deque, &value) == 0)
    {
        if (deque_push_back(&temp, value) != 0)
        {
            deque_free(&temp);
            return 1;
        }
    }

    while (deque_pop_front(&temp, &value) == 0)
    {
        if (deque_push_back(deque, value) != 0)
        {
            deque_free(&temp);
            return 1;
        }

        if (status == 0)
        {
            if (first == 0 && fputc(' ', file) == EOF)
                status = 1;

            if (fprintf(file, "%d", value) < 0)
                status = 1;

            first = 0;
        }
    }

    if (fputc('\n', file) == EOF) status = 1;

    return status;
}


// Сохранение результатов сортировки

int save_result(char* filename, Deque* deque, int sort_type)
{
    if (sort_type != 1 && sort_type != 2) return 1;

    FILE* file = fopen(filename, "w");

    if (file == NULL) return 1;

    int status = deque_write(file, deque);

    if (status == 0)
    {
        if (sort_type == 1) status = bubble_sort(deque);
        else status = heap_sort(deque);
    }

    if (status == 0) status = deque_write(file, deque);

    if (fclose(file) != 0) status = 1;

    return status;
}


// Вывод результатов из файла

int show_result(char* filename)
{
    FILE* file = fopen(filename, "r");

    if (file == NULL) return 1;

    int status = 0;

    for (int line = 0; line < 2; line++)
    {
        int ch = fgetc(file);

        if (ch == EOF)
        {
            status = 1;
            break;
        }

        if (line == 0)
            printf("Исходный ряд: ");
        else
            printf("Отсортированный ряд: ");

        while (ch != '\n' && ch != EOF)
        {
            putchar(ch);

            ch = fgetc(file);
        }

        putchar('\n');
    }

    if (ferror(file)) status = 1;

    if (fclose(file) != 0) status = 1;

    return status;
}