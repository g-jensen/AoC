#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

#define READ_BUF_SIZE 128
#define TREE '#'
#define GROUND '.'

void* memory_map(size_t len) {
    return mmap(NULL, len, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
}

size_t read_grid_size(char *read_buf, FILE *fp) {
	char c;
	size_t size = 0;
	while (fgets(read_buf, READ_BUF_SIZE, fp) != NULL) {
		int i;
		for (i = 0; (c = read_buf[i]) != '\0'; i++) {
			if (c == '\n') {
				size += i;
				return size;
			}
		}
		size += i;
	}
	return 0;
}

int read_grid(char *grid, size_t grid_size, FILE *fp) {
	for (size_t i = 0; i < grid_size; i++) {
		if (fread(grid+(grid_size*i), sizeof(*grid), grid_size, fp) == 0) return -1;
		fgetc(fp);
	}
	return 0;
}

size_t count_squares(char* grid, size_t grid_size, size_t top_left) {
	size_t squares = 0;
	size_t col = top_left % grid_size;
	size_t top_right = top_left+1;
	size_t bottom_left = top_left+grid_size;
	while (top_right % grid_size > col && bottom_left < grid_size*grid_size) {
		size_t bottom_right = bottom_left+(top_right-top_left);
		if (grid[top_left] == TREE && grid[top_right] == TREE && grid[bottom_left] == TREE && grid[bottom_right] == TREE) {
			squares++;
		}
		top_right++;
		bottom_left += grid_size;
	}
	return squares;
}

int main() {
	char read_buf[READ_BUF_SIZE];
	FILE *fp = fopen("./input", "r");
	
	size_t grid_size = read_grid_size(read_buf, fp);
	fseek(fp, 0, SEEK_SET);

	char *grid = memory_map(sizeof(*grid)*grid_size*grid_size);
	read_grid(grid, grid_size, fp);
	
	fclose(fp);
	
	size_t square_count = 0;
	for (size_t i = 0; i < grid_size*grid_size; i++) {
		if (grid[i] == GROUND) continue;
		square_count += count_squares(grid, grid_size, i);
	}
	printf("%ld\n", square_count);
}
