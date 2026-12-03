#include "core.h"

#include <stdio.h>

size_t count_squares(char* grid, size_t grid_size, size_t top_left) {
	size_t squares = 0;
	size_t col = top_left % grid_size;
	square_t square = {.tl = top_left, .tr = top_left+1, .bl = top_left+grid_size, .br = top_left+grid_size+1};
	while (square.tr % grid_size > col && square.bl < grid_size*grid_size) {
		if (square_is_tree(&square, grid)) squares++;
		square.tr++;
		square.bl += grid_size;
		square.br += grid_size+1;
	}
	return squares;
}

int main() {
	char *grid;
	size_t grid_size;
	init_grid(&grid, &grid_size);
		
	size_t square_count = 0;
	for (size_t i = 0; i < grid_size*grid_size; i++) {
		if (grid[i] == GROUND) continue;
		square_count += count_squares(grid, grid_size, i);
	}
	printf("%ld\n", square_count);
}
