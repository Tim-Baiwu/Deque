#include <stdio.h>
#include <locale.h>
#include <string.h>
#include "deque.h"
#include "io.h"
#include "utils.h"
#include "test/benchmark.h"

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "");

    char str[MAX_INPUT];

    int repeat = 1, status, file_flag = 0;
    int benchmark_flag = 0, sort_type;

    char* filename = NULL;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--file") == 0)
        {
            file_flag = 1;

            if (i + 1 < argc) filename = argv[i + 1];
        }
        else if (strcmp(argv[i], "--benchmark") == 0)
        {
            benchmark_flag = 1;
        }
    }

    if (file_flag != 0 && benchmark_flag != 0)
    {
        printf("Выберите только один режим: --file или --benchmark.\n");

        return 1;
    }

    if (benchmark_flag != 0)
    {
        return run_benchmark("test/benchmark.csv");
    }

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
        printf("Ошибка аргументов командной строки.\n");

        printf("Использование:\n");
        printf("  %s\n", argv[0]);
        printf("  %s --file имя_файла\n", argv[0]);
        printf("  %s --benchmark\n", argv[0]);

        return 1;
    }

    while (repeat != 0)
    {
        while (1)
        {
            printf("Выберите сортировку:\n");
            printf("1 - Пузырьковая\n");
            printf("2 - Пирамидальная\n");

            if (read_line(str) != 0)
            {
                if (ferror(stdin)) return 1;

                if (feof(stdin)) return 0;

                printf("Слишком длинный ответ. Введите 1 или 2.\n");

                continue;
            }

            str[strcspn(str, "\r\n")] = '\0';

            if (strcmp(str, "1") == 0)
            {
                sort_type = 1;
                break;
            }

            if (strcmp(str, "2") == 0)
            {
                sort_type = 2;
                break;
            }

            printf("Ошибка ввода. Введите 1 или 2.\n");
        }

        Deque deque = {0};

        printf("Введите ряд целых чисел:\n");

        if (read_line(str) != 0)
        {
            if (ferror(stdin)) return 1;

            if (feof(stdin)) break;

            printf("Ошибка чтения строки.\n");
        }
        else if (parse_line(str, &deque) != 0)
        {
            printf("Некорректный ввод чисел.\n");
        }
        else
        {
            status = save_result("result.txt", &deque, sort_type);

            if (status != 0)
            {
                printf("Ошибка сохранения результата.\n");
            }
            else
            {
                printf("Результат записан в result.txt.\n\n");

                if (show_result("result.txt") != 0)
                {
                    printf("Ошибка чтения результата.\n");
                }
            }
        }

        deque_free(&deque);

        while (1)
        {
            printf("\nПовторить работу? (1 - да, 0 - нет):\n");

            if (read_line(str) != 0)
            {
                if (ferror(stdin)) return 1;

                if (feof(stdin)) return 0;

                printf("Слишком длинный ответ. Введите 1 или 0.\n");

                continue;
            }

            str[strcspn(str, "\r\n")] = '\0';

            if (strcmp(str, "1") == 0)
            {
                repeat = 1;
                break;
            }

            if (strcmp(str, "0") == 0)
            {
                repeat = 0;
                break;
            }

            printf("Ошибка ввода. Введите 1 или 0.\n");
        }
    }

    return 0;
}