#include "core.h"

size_t count_squares(char* grid, size_t grid_size, size_t top_left) {
	size_t squares = 0;
	size_t col = top_left % grid_size;
	
	size_t top_right = top_left+1;
	size_t bottom_left = top_left+grid_size;
	size_t bottom_right = bottom_left+1;
	while (top_right % grid_size > col && bottom_left < grid_size*grid_size) {
		if (grid[top_left] == TREE && grid[top_right] == TREE && grid[bottom_left] == TREE && grid[bottom_right] == TREE) {
			squares++;
		}
		top_right++;
		bottom_left += grid_size;
		bottom_right += grid_size+1;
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
