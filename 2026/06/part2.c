#include "core.h"

node_t next_diag_node(node_t prev, node_t *next, neighbors_t* nhbrs_map) {
	neighbors_t *a_nhbrs = &nhbrs_map[next[0]];
	neighbors_t *b_nhbrs = &nhbrs_map[next[1]];
	for (int i = 0; i < a_nhbrs->len; i++) {
		node_t a_i = a_nhbrs->buf[i];
		for (int j = 0; j < b_nhbrs->len; j++) {
			node_t b_j = b_nhbrs->buf[j];
			if (a_i == b_j && a_i != prev) {
				return a_i;
			}
		}
	}
	return 0;
}

void set_next(node_t *next, node_t *prev, neighbors_t *nhbrs) {
	uint8_t next_idx = 0;
	for (int j = 0; j < nhbrs->len; j++) {
		node_t n_j = nhbrs->buf[j];
		if (n_j != prev[0] && n_j != prev[1]) {
			next[next_idx++] = n_j;
		}
	}
}

typedef struct {
	uint8_t x;
	uint8_t y;
} vec2_t;

void fill_diagonal(node_t start, node_t *prev, vec2_t coords, neighbors_t *nhbrs_map, vec2_t *coords_map) {
	node_t current = start;
	coords_map[current] = coords;
	neighbors_t *nhbrs = &nhbrs_map[current];
	node_t next[2];
	while (current == start || nhbrs->len == 4 || nhbrs->len == 2) {
		set_next(next, prev, nhbrs);
		current = next_diag_node(current, next, nhbrs_map);
		coords.x += 1;
		coords.y += 1;
		coords_map[current] = coords;
		nhbrs = &nhbrs_map[current];
		prev[0] = next[0]; prev[1] = next[1];
		if (nhbrs->len == 2) break;
	}
}

node_t next_adj_node(node_t current, node_t prev, neighbors_t *nhbrs_map, vec2_t *coords_map) {
	neighbors_t *nhbrs = &nhbrs_map[current];
	for (int i = 0; i < nhbrs->len; i++) {
		node_t nhbr = nhbrs->buf[i];
		if (nhbr != prev && (nhbrs_map[nhbr].len == 3 || nhbrs_map[nhbr].len == 2)) {
			return nhbr;
		}
	}
	return 0;
}

void fill_coords(vec2_t *coords_map, node_t corner, neighbors_t *nhbrs_map) {
	vec2_t coords = {.x=0,.y=0};
	node_t prev[2] = {};
	fill_diagonal(corner, prev, coords, nhbrs_map, coords_map);
	neighbors_t *nhbrs = &nhbrs_map[corner];
	node_t prev_adj;
	node_t adj_0 = nhbrs->buf[0];
	node_t adj_1 = nhbrs->buf[1];

	prev_adj = corner;
	while (nhbrs_map[adj_0].len != 2) {
		coords.x++;
		prev[0] = prev_adj; prev[1] = 0;
		fill_diagonal(adj_0, prev, coords, nhbrs_map, coords_map);
		
		node_t temp_prev = prev_adj;
		prev_adj = adj_0;
		adj_0 = next_adj_node(adj_0, temp_prev, nhbrs_map, coords_map);
	}
	coords.x++;
	coords_map[adj_0] = coords;

	coords = (vec2_t){.x=0,.y=0};	
	prev_adj = corner;
	while (nhbrs_map[adj_1].len != 2) {
		coords.y++;
		prev[0] = prev_adj; prev[1] = 0;
		fill_diagonal(adj_1, prev, coords, nhbrs_map, coords_map);
		
		node_t temp_prev = prev_adj;
		prev_adj = adj_1;
		adj_1 = next_adj_node(adj_1, temp_prev, nhbrs_map, coords_map);
	}
	coords.y++;
	coords_map[adj_1] = coords;
}

int is_corner(neighbors_t *nhbrs) {
	return nhbrs->len == 2;
}

node_t node_by_coord(vec2_t coord, vec2_t *coordinates_map) {
	for (int n = 1; n <= NODE_COUNT; n++) {
		if (coordinates_map[n].x == coord.x && coordinates_map[n].y == coord.y) {
			return n;
		}
	}
	return 0;
}

int main() {
	neighbors_t neighbors_map[NODE_COUNT+1] = {};

	FILE* fp = fopen("../inputs/06", "r");
	read_neighbors(neighbors_map, fp);
	fclose(fp);

	vec2_t coordinates_map[NODE_COUNT+1];
	for (int n = 1; n <= NODE_COUNT; n++) {
		if (n == 294) continue;
		if (n == 491) continue;
		if (n == 1136) continue;
		if (is_corner(&neighbors_map[n])) {
			printf("%d\n",n);
			fill_coords(coordinates_map, n, neighbors_map);
			break;
		}
	}

	for (int y = 0; y <= 41; y++) {
		for (int x = 0; x <= 41; x++) {
			node_t n = node_by_coord((vec2_t){.x=y,.y=x},coordinates_map);
			if (n == 1 || n == 2 || n == 3) {
				printf("%d ", n);
			} else if (n == 2026) {
				printf("x ");
			} else {
				printf("__");
			}
		}
		printf("\n");
	}
}
