#include "core.h"

#include <stdio.h>
#include <stdint.h>

#define READ_BUF_SIZE 1024
#define BARCODE_MAX_SIZE 15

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
	fclose(fp);
	printf("%d\n", total_instructions);
}
