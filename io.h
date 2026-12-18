#ifndef IO_H
#define IO_H

#include "deque.h"

int read_choice(int* choice, int min, int max);
int read_deque(Deque* deque);
int save_result(char* filename, Deque* deque, int sort_type);
int show_result(char* filename);

#endif