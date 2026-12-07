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

int read_neighbors(neighbors_t *neighbors_map, FILE *fp);
