#include "core.h"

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


