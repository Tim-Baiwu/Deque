#include <stdio.h> 
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>
#include "sort.h"

int deque_write(FILE* file, Deque* deque)
{
    Deque temp;
    deque_init(&temp);

    int value;
    int success = 1;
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


int save_result(char* filename, Deque* deque)
{
    int success;
    FILE* file = fopen(filename, "w");

    if (file == NULL) return 0;

    success = deque_write(file, deque);

    if (success != 0) success = bubble_sort(deque);

    if (success != 0) success = deque_write(file, deque);

    if (fclose(file) != 0) success = 0;

    return success;
}

int row_space(char symbol)
{
    return symbol == ' '  || symbol == '\t' || symbol == '\n';
}

int parse_line(char* line, Deque* deque)
{
    char* current = line;
    int has_number = 0, number;
    char* end;

    for (;;) 
    {
        while (row_space(*current) != 0) current++;

        if (*current == '\0') return has_number;

        if (*current != '+' && *current != '-' && (*current < '0' || *current > '9')) break;

        number = _strtoi64(current, &end, 10);

        if (end == current) break;

        if (*end != '\0' && row_space(*end) == 0) break;

        if (number < INT_MIN || number > INT_MAX) break;

        if (deque_push_back(deque, (int)number) == 0) break;

        has_number = 1;
        current = end;
    }

    deque_free(deque);
    return 0;
}

char* read_line(FILE* input)
{
    size_t capacity = 64, length = 0;
    char* line = (char*)calloc(capacity, sizeof *line);
    char* larger;
    int symbol;

    if (line == NULL) return NULL;

    while ((symbol = fgetc(input)) != EOF && symbol != '\n') 
    {
        if (length == capacity - 1) 
        {
            if (capacity > SIZE_MAX / 2) 
            {
                free(line);
                return NULL;
            }

            larger = (char*)realloc(line, capacity * 2);
            if (larger == NULL) 
            {
                free(line);
                return NULL;
            }

            line = larger;
            capacity *= 2;
        }

        line[length] = (char)symbol;
        length++;
    }

    if (ferror(input) != 0 || (symbol == EOF && length == 0)) 
    {
        free(line);
        return NULL;
    }

    line[length] = '\0';
    return line;
}
