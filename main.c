#include <stdio.h>
#include <locale.h>
#include <string.h>
#include "io.h"
#include "utils.h"
#include "test/benchmark.h"

int main(int argc, char** argv)
{
    setlocale(LC_ALL, "");

    int file_flag = 0;
    int benchmark_flag = 0;

    char* filename = NULL;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--file") == 0)
        {
            file_flag = 1;

            if (i + 1 < argc) filename = argv[i + 1];
        }
        else if (strcmp(argv[i], "--benchmark") == 0) benchmark_flag = 1;
    }

    if (file_flag != 0 && benchmark_flag != 0)
    {
        printf("Выберите только один режим.\n");

        return 1;
    }

    if (benchmark_flag != 0) return run_benchmark("test/benchmark.csv");

    if (file_flag != 0)
    {
        if (filename == NULL)
        {
            printf("Не указано имя файла.\n");

            return 1;
        }

        if (show_result(filename) != 0)
        {
            printf("Ошибка чтения файла.\n");

            return 1;
        }

        return 0;
    }

    if (argc != 1)
    {
        printf("Использование:\n");
        printf("  %s\n", argv[0]);
        printf("  %s --file имя_файла\n", argv[0]);
        printf("  %s --benchmark\n", argv[0]);

        return 1;
    }

    int repeat = 1;
    int sort_type;

    while (repeat != 0)
    {

        printf("Выберите сортировку:\n");
        printf("1 - Пузырьковая\n");
        printf("2 - Пирамидальная\n");

        while (read_choice(&sort_type, 1, 2) != 0)
        {
            if (ferror(stdin)) return 1;

            if (feof(stdin)) return 0;

            printf("Введите 1 или 2.\n");
        }

        Deque deque = {0};

        printf("Введите ряд целых чисел:\n");

        if (read_deque(&deque) != 0)
        {
            if (ferror(stdin)) return 1;
            if (feof(stdin)) return 0;

            printf("Не удалось прочитать ряд чисел.\n");
        }
        else if (save_result("result.txt", &deque, sort_type) != 0)
        {
            printf("Ошибка сохранения результата.\n");
        }
        else
        {
            printf("Результат записан в result.txt.\n\n");

            if (show_result("result.txt") != 0) printf("Ошибка чтения результата.\n");
        }

        deque_free(&deque);

        if (feof(stdin)) break;

        printf("\nПовторить работу? (1 - да, 0 - нет)\n");

        while (read_choice(&repeat, 0, 1) != 0)
        {
            if (ferror(stdin)) return 1;
            if (feof(stdin)) return 0;

            printf("Введите 1 или 0.\n");
        }
    }

    return 0;
}