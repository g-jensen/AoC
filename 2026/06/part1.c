#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#define NODE_COUNT 2026
#define MAX_NEIGHBORS 4
#define MAX_NEIGHBORS_BUF NODE_COUNT*MAX_NEIGHBORS

typedef struct {
	uint16_t buf[MAX_NEIGHBORS_BUF];
	uint16_t len;
} neighbors_buf_t;

typedef struct {
	uint16_t *buf;
	uint8_t len;
} neighbors_t;

#define MAX_DIGITS 4

typedef struct {
	char buf[MAX_DIGITS+1];
	uint8_t len;
} digits_t;

#define READ_BUF_MAX 1024

int read_neighbors(neighbors_buf_t *neighbors_buf, neighbors_t *neighbors_map, FILE *fp) {
	uint16_t node = 0;
	neighbors_t neighbors = {};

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
			if (c == ',') {
				digits.buf[digits.len] = '\0';
				digits.len = 0;
				neighbors_buf->buf[neighbors_buf->len++] = atoi(digits.buf);
				neighbors.len++;
				continue;
			}
			if (c == '\n') {
				digits.buf[digits.len] = '\0';
				digits.len = 0;
				neighbors_buf->buf[neighbors_buf->len++] = atoi(digits.buf);
				neighbors.len++;
				neighbors_map[node-1] = neighbors;
				neighbors = (neighbors_t){};
				continue;
			}
			if (neighbors.buf == NULL) {
				neighbors.buf = neighbors_buf->buf+neighbors_buf->len;
			}
			if (digits.len >= MAX_DIGITS) return 1;
			if (neighbors_buf->len >= MAX_NEIGHBORS_BUF) return 1;
			digits.buf[digits.len++] = c;
		}
	}
	return 0;
}

int main() {
	neighbors_buf_t neighbors_buf;
	neighbors_buf.len = 0;
	neighbors_t neighbors_map[NODE_COUNT] = {};

	FILE* fp = fopen("../inputs/06", "r");
	read_neighbors(&neighbors_buf, neighbors_map, fp);
	fclose(fp);

	for (int n = 1; n <= NODE_COUNT; n++) {
		neighbors_t neighbors = neighbors_map[n-1];
		if (neighbors.len > 0) {
			printf("%d-", n);
		}
		for (int i = 0; i < neighbors.len; i++) {
			printf("%d",neighbors.buf[i]);
			if (i == neighbors.len-1) {
				printf("\n");
			} else {
				printf(",");
			}
		}
	}
}
