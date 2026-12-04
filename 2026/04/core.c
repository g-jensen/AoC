#include "core.h"

#include <stdint.h>
#include <string.h>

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
		memcpy(barcode, barcode_copy_buf, sizeof(*barcode)*len);
	};
	return len;
}
