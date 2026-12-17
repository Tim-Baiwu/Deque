#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "io.h"
#include "sorts.h"

int deque_write(FILE* file, Deque* deque)
{
    Deque temp = {0};

    int success = 1, value;
    char* sep = "";

    while (deque_pop_front(deque, &value) != 0) 
    {
        if (deque_push_back(&temp, value) == 0)
        {
            deque_free(&temp);
            return 0;
        }
    }

    while (deque_pop_front(&temp, &value) != 0) 
    {
        if (deque_push_back(deque, value) == 0) 
        {
            deque_free(&temp);
            return 0;
        }

        if (success != 0) 
        {
            if (fprintf(file, "%s%d", sep, value) < 0) success = 0;
            sep = " ";
        }
    }

    if (success != 0 && fputc('\n', file) == EOF) success = 0;

    return success;
}

int save_result(char* filename, Deque* deque, int sort_type)
{
    if (sort_type != 1 && sort_type != 2) return 0;
    
    int success;
    FILE* file = fopen(filename, "w");

    if (file == NULL) return 0;

    success = deque_write(file, deque);

    if (success != 0)
    {
        if (sort_type == 1) success = bubble_sort(deque);
        else success = heap_sort(deque);
    }

    if (success != 0) success = deque_write(file, deque);

    if (fclose(file) != 0) success = 0;

    return success;
}

int read_line(char* str)
{
    if (str == NULL) return 0;

    if (fgets(str, MAX_INPUT, stdin) == NULL) return 0;

    if (strchr(str, '\n') == NULL)
    {
        int ch = getchar();

        if (ch == '\n') return 1;

        if (ch == EOF)
        {
            if (ferror(stdin)) return 0;
            return 1;
        }

        while (fgets(str, MAX_INPUT, stdin) != NULL)
        {
            if (strchr(str, '\n') != NULL) break;
        }

        return 0;
    }
    return 1;
}

int row_space(char symbol)
{
    return symbol == ' '  || symbol == '\t' || symbol == '\n';
}

int parse_line(char* str, Deque* deque)
{
    char* current = str;
    char* end;
    int has_number = 0;
    long long number;

    while (1)
    {
        while (row_space(*current)) current++;

        if (*current == '\0') return has_number;

        number = _strtoi64(current, &end, 10);

        if (end == current) break;

        if (number < INT_MIN || number > INT_MAX) break;

        if (*end != '\0' && row_space(*end) == 0) break;

        if (deque_push_back(deque, (int)number) == 0) break;

        has_number = 1;
        current = end;
    }

    deque_free(deque);

    return 0;
}

int show_result(char* filename)
{
    FILE* file = fopen(filename, "r");

    if (file == NULL) return 0;

    char original[MAX_INPUT + 1];
    char sorted[MAX_INPUT + 1];

    if (fgets(original, sizeof(original), file) == NULL ||
        strchr(original, '\n') == NULL ||
        fgets(sorted, sizeof(sorted), file) == NULL)
    {
        fclose(file);
        return 0;
    }

    original[strcspn(original, "\r\n")] = '\0';
    sorted[strcspn(sorted, "\r\n")] = '\0';

    if (fclose(file) != 0) return 0;

    printf("Исходный ряд: %s\n", original);
    printf("Отсортированный ряд: %s\n", sorted);

    return 1;
}