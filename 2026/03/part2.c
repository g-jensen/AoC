#include "core.h"

typedef struct {
	size_t tl;
	size_t tr;
	size_t bl;
	size_t br;
} square_t;

int square_is_tree(square_t *s, char *grid) {
	return (grid[s->tl] == TREE && grid[s->tr] == TREE && grid[s->bl] == TREE && grid[s->br] == TREE);
}

size_t count_tree_square_rotations(char *grid, size_t grid_size, square_t square) {
	size_t squares = 0;
	size_t rotations = square.tr-square.tl;
	for (int i = 0; i < rotations; i++) {
		if (square_is_tree(&square, grid)) squares++;
		square.tl++;
		square.tr += grid_size;
		square.br--;
		square.bl -= grid_size;
	}
	return squares;
}

size_t count_tree_squares(char* grid, size_t grid_size, size_t top_left) {
	size_t squares = 0;
	size_t col = top_left % grid_size;
	square_t square = {.tl = top_left, .tr = top_left+1, .bl = top_left+grid_size, .br = top_left+grid_size+1};
	while (square.tr % grid_size > col && square.bl < grid_size*grid_size) {	
		squares += count_tree_square_rotations(grid, grid_size, square);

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
		
	size_t tree_square_count = 0;
	for (size_t i = 0; i < grid_size*grid_size; i++) {
		tree_square_count += count_tree_squares(grid, grid_size, i);
	}
	printf("%ld\n", tree_square_count);
}
