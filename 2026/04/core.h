#pragma once

#include <stdint.h>

typedef enum {
	R,O,Y,G,B,V,Q,
	NUM_COLORS // keep at the end
} COLOR;

#define BARCODE_END -1

int8_t color_to_idx(char color);
int min_instructions(int8_t *barcode, int8_t *barcode_copy_buf);
