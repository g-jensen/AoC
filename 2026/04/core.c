#include "core.h"

#include <string.h>

int does_len_pass(int len, char *barcode, int barcode_len) {
	if (len >= barcode_len) return 1;
	for (int i = 0; i < len; i++) {
		for (int k = len; i+k < barcode_len; k+=len) {
			char c_i = barcode[i];
			char c_k = barcode[i+k];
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
	int i;
	for (i = 0; barcode[i] != '\0'; i++) barcode_copy_buf[i] = barcode[i];
	barcode_copy_buf[i] = '\0';

	int len;
	for (len = 1; !does_len_pass(len, barcode, i); len++) {
		memcpy(barcode, barcode_copy_buf, sizeof(*barcode)*len);
	};
	return len;
}
