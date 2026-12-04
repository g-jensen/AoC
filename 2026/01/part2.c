#include "core.h"

int count_map[COUNT_MAP_MAX] = {};
int top_k[K];
char read_buf[READ_BUF_MAX];
char num_buf[NUM_LEN+1];

void inc_count_map(int n) {
	count_map[n-COUNT_MAP_OFFSET]++;
}

int main() {
	for (size_t i = 0; i < K; i++) top_k[i] = COUNT_MAP_MAX+COUNT_MAP_OFFSET-1;
	count_map[COUNT_MAP_MAX-1] = COUNT_MAP_MAX;
	
	FILE* fp = fopen("../inputs/01", "r");
	read_nums(read_buf, num_buf, fp, inc_count_map);	
	fclose(fp);

	for (size_t i = 0; i < COUNT_MAP_MAX; i++) {
		int c = count_map[i];
		int n = i+COUNT_MAP_OFFSET;
		
		if (c == 0) continue;
		for (size_t j = 0; j < K; j++) {
			if (c < count_map[top_k[j]-COUNT_MAP_OFFSET]) {
				for (int k = K-1; k >= j; k--) top_k[k] = top_k[k-1];
				top_k[j] = n;
				break;
			}
		}
	}

	int product = 1;
	for (size_t i = 0; i < K; i++) product *= top_k[i];
	printf("%d\n", product);
}
