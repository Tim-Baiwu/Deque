#ifndef IO_H
#define IO_H

#include "deque.h"

#define MAX_INPUT 1000

int read_line(char* str);
int parse_line(char* str, Deque* deque);
int save_result(char* filename, Deque* deque, int sort_type);
int show_result(char* filename);

#endif