#include "core.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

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

char read_buf[READ_BUF_SIZE];

void init_grid(char **grid, size_t *grid_size) {
	FILE *fp = fopen("../inputs/03", "r");
	
	*grid_size = read_grid_size(read_buf, fp);
	fseek(fp, 0, SEEK_SET);

	*grid = memory_map(sizeof(**grid)*(*grid_size)*(*grid_size));
	read_grid(*grid, *grid_size, fp);
	
	fclose(fp);
}

int square_is_tree(square_t *s, char *grid) {
	return (grid[s->tl] == TREE && grid[s->tr] == TREE && grid[s->bl] == TREE && grid[s->br] == TREE);
}
