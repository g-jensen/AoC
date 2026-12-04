#include "core.h"

#include <string.h>

int is_len_valid(int len, char *barcode, int barcode_len) {
	if (len >= barcode_len) return 1;
	for (int i = 0; i < len; i++) {
		for (int k = i+len; k < barcode_len; k+=len) {
			char c_i = barcode[i];
			char c_k = barcode[k];
			if (c_i != c_k && c_i != '?' && c_k != '?') {
				return 0;
			}
			if (c_i == '?' && c_k != '?') {
				barcode[i] = c_k;
			}
		}
	}
	return 1;
}

int min_instructions(char *barcode, char *barcode_copy_buf) {
	int b_len;
	for (b_len = 0; barcode[b_len] != '\0'; b_len++) barcode_copy_buf[b_len] = barcode[b_len];
	barcode_copy_buf[b_len] = '\0';

	int len;
	for (len = 1; !is_len_valid(len, barcode, b_len); len++) {
		memcpy(barcode, barcode_copy_buf, sizeof(*barcode)*len);
	};
	return len;
}
