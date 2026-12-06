#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

// it's really a 41x41 grid but contains '2026' for some reason
#define GRID_SIZE 41
#define NODE_COUNT (45*45 + 1)

#define MAX_NEIGHBORS 4

typedef uint16_t node_t;

typedef struct {
	node_t buf[MAX_NEIGHBORS];
	uint8_t len;
} neighbors_t;

#define MAX_DIGITS 4

typedef struct {
	char buf[MAX_DIGITS+1];
	uint8_t len;
} digits_t;

#define READ_BUF_MAX 1024

int add_neighbor(neighbors_t *neighbors, node_t neighbor) {
	if (neighbors->len >= MAX_NEIGHBORS) return 1;
	neighbors->buf[neighbors->len++] = neighbor;
	return 0;
}

int read_neighbors(neighbors_t *neighbors_map, FILE *fp) {
	node_t node = 0;

	digits_t digits;
	digits.len = 0;

	char read_buf[READ_BUF_MAX];
	char c;
	while (fgets(read_buf, READ_BUF_MAX, fp) != NULL) {
		for (int i = 0; (c = read_buf[i]) != '\0'; i++) {
			if (c == '-') {
				digits.buf[digits.len] = '\0';
				digits.len = 0;
				node = atoi(digits.buf);
				if (node > NODE_COUNT) return 1;
				continue;
			}
			if (c == ',' || c == '\n') {
				digits.buf[digits.len] = '\0';
				digits.len = 0;
				node_t neighbor = atoi(digits.buf);
				add_neighbor(&neighbors_map[node], neighbor);
				add_neighbor(&neighbors_map[neighbor], node);
				continue;
			}
			if (digits.len >= MAX_DIGITS) return 1;
			digits.buf[digits.len++] = c;
		}
	}
	return 0;
}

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
