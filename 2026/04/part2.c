#include "core.h"

#include <stdio.h>
#include <stdint.h>
#include <sys/mman.h>

#define READ_BUF_SIZE 1024

void* memory_map(size_t len) {
    return mmap(NULL, len, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
}

size_t read_barcode_len(char *read_buf, FILE *fp) {
	char c;
	size_t size = 0;
	while (fgets(read_buf, READ_BUF_SIZE, fp) != NULL) {
		for (size_t i = 0; (c = read_buf[i]) != '\0'; i++) {
			if (c == '\n') continue;
			size++;
		}
	}
	return size;
}

int main() {
	char read_buf[READ_BUF_SIZE];

	FILE *fp = fopen("./input", "r");
	size_t barcode_len = read_barcode_len(read_buf, fp);
	int8_t *barcode_buf = memory_map(sizeof(*barcode_buf)*barcode_len);
	int8_t *barcode_copy_buf = memory_map(sizeof(*barcode_copy_buf)*barcode_len);
	size_t barcode_buf_idx = 0;
	
	char c;
	fseek(fp, 0, SEEK_SET);
	while (fgets(read_buf, READ_BUF_SIZE, fp) != NULL) {
		for (int i = 0; (c = read_buf[i]) != '\0'; i++) {
			if (c == '\n') continue;
			barcode_buf[barcode_buf_idx++] = color_to_idx(c);
		}
	}
	fclose(fp);
	barcode_buf[barcode_buf_idx] = BARCODE_END;

	printf("%d\n", min_instructions(barcode_buf, barcode_copy_buf));
}
