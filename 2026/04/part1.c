#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define READ_BUF_SIZE 1024
#define BARCODE_MAX_SIZE 15

typedef enum {
	R,O,Y,G,B,V,Q,
	NUM_COLORS // keep at the end
} COLOR;

#define BARCODE_END -1

int8_t color_to_idx(char color) {
	switch (color) {
		case 'r': return R;
		case 'o': return O;
		case 'y': return Y;
		case 'g': return G;
		case 'b': return B;
		case 'v': return V;
		case '?': return Q;
		default: return BARCODE_END;
	}
}

int len_passes(int len, int8_t *barcode, int barcode_len) {
	if (len >= barcode_len) return 1;
	for (int i = 0; i < len; i++) {
		for (int k = len; i+k < barcode_len; k+=len) {
			int8_t idx_i = barcode[i];
			int8_t idx_k = barcode[i+k];
			if (idx_i != idx_k && idx_i != Q && idx_k != Q) {
				return 0;
			}
			if (idx_i == Q && idx_k != Q) {
				barcode[i] = idx_k;
			}
		}
	}
	return 1;
}

int min_instructions(int8_t *barcode, int8_t *barcode_copy_buf) {
	int i;
	for (i = 0; barcode[i] != BARCODE_END; i++) barcode_copy_buf[i] = barcode[i];
	barcode_copy_buf[i] = BARCODE_END;

	int len;
	for (len = 1; !len_passes(len, barcode, i); len++) {
		memcpy(barcode, barcode_copy_buf, sizeof(*barcode)*i);
	};
	return len;
}

int main() {
	char read_buf[READ_BUF_SIZE];
	int8_t barcode_buf[BARCODE_MAX_SIZE+1];
	int8_t barcode_copy_buf[BARCODE_MAX_SIZE+1];
	int barcode_buf_idx = 0;
	FILE *fp = fopen("./input", "r");
	char c;
	unsigned int total_instructions = 0;
	while (fgets(read_buf, READ_BUF_SIZE, fp) != NULL) {
		for (int i = 0; (c = read_buf[i]) != '\0'; i++) {
			if (c != '\n') {
				barcode_buf[barcode_buf_idx++] = color_to_idx(c);
				continue;
			}
			barcode_buf[barcode_buf_idx] = BARCODE_END;
			barcode_buf_idx = 0;

			total_instructions += min_instructions(barcode_buf, barcode_copy_buf);
		}
	}
	printf("%d\n", total_instructions);
}
