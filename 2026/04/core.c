#include "core.h"

#include <string.h>

int is_len_valid(int len, char *barcode, int barcode_len) {
	if (len >= barcode_len) return 1;
	for (int i = 0; i < len; i++) {
		char expected = '?';
		char c_i = barcode[i];
		if (c_i != '?') expected = c_i;
		for (int k = i+len; k < barcode_len; k+=len) {
			char c_k = barcode[k];
			if (c_k == '?') continue;

			if (expected == '?') {
				expected = c_k;
				continue;
			}

			if (c_k != expected) return 0;
		}
	}
	return 1;
}

int min_instructions(char *barcode, int barcode_len) {
	int len = 1;
	while (!is_len_valid(len, barcode, barcode_len)) len++;
	return len;
}
