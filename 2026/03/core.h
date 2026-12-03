#pragma once

#define READ_BUF_SIZE 128
#define TREE '#'
#define GROUND '.'

#include <stddef.h>

typedef struct {
	size_t tl;
	size_t tr;
	size_t bl;
	size_t br;
} square_t;

void* memory_map(size_t);
void init_grid(char **grid, size_t *grid_size);
int square_is_tree(square_t *s, char *grid);
