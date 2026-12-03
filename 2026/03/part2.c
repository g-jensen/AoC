#include "core.h"

#include <stdio.h>

size_t count_trees(char* grid, size_t grid_size) {
	size_t count = 0;
	size_t grid_capacity = grid_size*grid_size;
	for (size_t i = 0; i < grid_capacity; i++) {
		if (grid[i] == TREE) count++;
	}
	return count;
}

void fill_trees(size_t *trees, char* grid, size_t grid_size) {
	size_t tree_idx = 0;
	size_t grid_capacity = grid_size*grid_size;
	for (size_t i = 0; i < grid_capacity; i++) {
		if (grid[i] == TREE) trees[tree_idx++] = i;
	}
}

int main() {
	char *grid;
	size_t grid_size;
	init_grid(&grid, &grid_size);

	size_t tree_count = count_trees(grid, grid_size);
	size_t *trees = memory_map(sizeof(*trees)*tree_count);
	fill_trees(trees, grid, grid_size);

	size_t tree_square_count = 0;
	for (size_t i = 0; i < tree_count-1; i++) {
		size_t x_1 = trees[i] % grid_size;
		size_t y_1 = trees[i] / grid_size;
		for (size_t j = i+1; j < tree_count; j++) {
			size_t x_0 = trees[j] % grid_size;
			size_t y_0 = trees[j] / grid_size;

			long dx = x_1 - x_0;
			if (dx < 0) continue;
			long dy = y_1 - y_0;
			long new_x = x_0 - dy;
			long new_y = y_0 + dx;
			if (new_x < 0 || new_x >= grid_size) continue;
			if (new_y < 0 || new_y >= grid_size) continue;
			long corner_x = new_x + dx;
			long corner_y = new_y + dy;
			if (corner_x < 0 || corner_x >= grid_size) continue;
			if (corner_y < 0 || corner_y >= grid_size) continue;

			if (grid[new_y*grid_size + new_x] == TREE && grid[corner_y*grid_size + corner_x] == TREE) {
				tree_square_count++;
			}
		}
	}
	printf("%ld\n", tree_square_count);
}
