#include "core.h"

void insert_into_top_k(int *top_k, int *count_map, int n) {
	int c = count_map[n-COUNT_MAP_OFFSET];
	if (c <= count_map[top_k[0]-COUNT_MAP_OFFSET]) return;
	int found_self = 0;
	int self = 0;
	int pivot = 0;
	for (int i = 0; i < K; i++) {
		if (count_map[top_k[i]-COUNT_MAP_OFFSET] < c) {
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

int count_map[COUNT_MAP_MAX] = {};
int top_k[K];

void handle_top_k(int n) {
	count_map[n-COUNT_MAP_OFFSET]++;
	insert_into_top_k(top_k, count_map, n);
}

int main() {
	FILE* fp = fopen("../inputs/01", "r");
	char read_buf[READ_BUF_MAX];
	char num_buf[NUM_LEN+1];
	for (size_t i = 0; i < K; i++) top_k[i] = COUNT_MAP_MAX+COUNT_MAP_OFFSET-1;

	read_nums(read_buf, num_buf, fp, handle_top_k);	

	fclose(fp);

	int product = 1;
	for (size_t i = 0; i < K; i++) product *= top_k[i];
	printf("%d\n", product);
}
