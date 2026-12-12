#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "deque.h"

char* read_line(FILE* input);
int save_result(char* filename, Deque* deque);
int parse_line(char* line, Deque* deque);


#endif