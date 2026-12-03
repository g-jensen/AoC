#include "core.h"

#include <stdlib.h>

void read_nums(char *read_buf, char* num_buf, FILE *fp, void (*callback)(int n)) {
	int num_buf_idx = 0;
	while (fgets(read_buf, READ_BUF_MAX, fp) != NULL) {
		for (size_t j = 0; read_buf[j] != '\0'; j++) {
			if (num_buf_idx < NUM_LEN) {
				num_buf[num_buf_idx++] = read_buf[j];
				continue;
			}
			num_buf_idx = 0;
			num_buf[NUM_LEN] = '\0';
			
			int n = atoi(num_buf);
			callback(n);
		}
	}
}
