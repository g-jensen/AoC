#include "core.h"

node_t next_node(neighbors_t *neighbors_map, node_t *next, node_t prev) {
	neighbors_t *a_neighbors = &neighbors_map[next[0]];
	neighbors_t *b_neighbors = &neighbors_map[next[1]];
	for (int i = 0; i < a_neighbors->len; i++) {
		node_t a_i = a_neighbors->buf[i];
		for (int j = 0; j < b_neighbors->len; j++) {
			node_t b_j = b_neighbors->buf[j];
			if (a_i == b_j && a_i != prev) {
				return a_i;
			}
		}
	}
	return 1;
}

void set_next(node_t *next, node_t *prev, neighbors_t *neighbors) {
	uint8_t next_idx = 0;
	for (int j = 0; j < neighbors->len; j++) {
		node_t n_j = neighbors->buf[j];
		if (n_j != prev[0] && n_j != prev[1]) {
			next[next_idx++] = n_j;
		}
	}
}

int main() {
	neighbors_t neighbors_map[NODE_COUNT+1] = {};

	FILE* fp = fopen("../inputs/06", "r");
	read_neighbors(neighbors_map, fp);
	fclose(fp);

	node_t corner = 0;
	for (int n = 1; n <= NODE_COUNT; n++) {
		if (neighbors_map[n].len == 2) {
			corner = n;
			break;
		}
	}

	neighbors_t *neighbors = &neighbors_map[corner];
	node_t prev[2] = {};
	node_t next[2];
	for (int i = 0; i < GRID_SIZE/2; i++) {
		set_next(next, prev, neighbors);
		corner = next_node(neighbors_map, next, corner);
		neighbors = &neighbors_map[corner];
		prev[0] = next[0];
		prev[1] = next[1];
	}
	printf("%d\n", corner);
}
