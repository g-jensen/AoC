#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

#define READ_BUF_SIZE 128
#define TREE '#'
#define GROUND '.'

void init_grid(char **grid, size_t *grid_size);
