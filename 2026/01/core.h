#pragma once

#include <stdio.h>

#define READ_BUF_MAX 1024
#define NUM_LEN 3 // dictates COUNT_MAP_MAX and COUNT_MAP_OFFSET
#define COUNT_MAP_MAX 900+1
#define K 3
#define COUNT_MAP_OFFSET 100

void read_nums(char *read_buf, char* num_buf, FILE *fp, void (*callback)(int n));
