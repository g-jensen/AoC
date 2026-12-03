#include <stdio.h>
#include <stdlib.h>

#define READ_BUF_MAX 1024
#define NUM_LEN 3 // dictates COUNT_MAP_MAX and COUNT_MAP_OFFSET
#define COUNT_MAP_MAX 900+1
#define K 3
#define COUNT_MAP_OFFSET 100



void insert_into_top_k(int *top_k, int *count_map, int n) {
	int c = count_map[n-COUNT_MAP_OFFSET];
	if (c <= count_map[top_k[0]-COUNT_MAP_OFFSET]) return;
	int found_self = 0;
	int self = 0;
	int pivot = 0;
	for (int i = 0; i < K; i++) {
		if (count_map[top_k[i]-COUNT_MAP_OFFSET] == 0 || count_map[top_k[i]-COUNT_MAP_OFFSET] < c) {
			pivot = i;
		}
		if (top_k[i] == n) {
			found_self = 1;
			self = i;
		}
	}
	if (found_self) {
		int temp = top_k[self];
		top_k[self] = top_k[pivot];
		top_k[pivot] = temp;
	} else {
		top_k[pivot] = n;
	}
}

int main() {
	FILE* fp = fopen("./input", "r");
	char read_buf[READ_BUF_MAX];
	char num_buf[NUM_LEN+1];
	int num_buf_idx = 0;
	int count_map[COUNT_MAP_MAX] = {0};
	int top_k[K];
	for (size_t i = 0; i < K; i++) top_k[i] = COUNT_MAP_MAX+COUNT_MAP_OFFSET-1;

	while (fgets(read_buf, READ_BUF_MAX, fp) != NULL) {
		for (size_t j = 0; read_buf[j] != '\0'; j++) {
			if (num_buf_idx < NUM_LEN) {
				num_buf[num_buf_idx++] = read_buf[j];
				continue;
			}
			num_buf_idx = 0;
			num_buf[NUM_LEN] = '\0';
			
			int n = atoi(num_buf);
			count_map[n-COUNT_MAP_OFFSET]++;
			insert_into_top_k(top_k, count_map, n);
		}
	}

	fclose(fp);

	int product = 1;
	for (size_t i = 0; i < K; i++) product *= top_k[i];
	printf("%d\n", product);
}
