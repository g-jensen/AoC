#include <sys/mman.h>
#include <stdio.h>
#include <string.h>

void* memory_map(size_t len) {
    return mmap(NULL, len, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
}

void extend(char *str, int len, int max_len) {
	for (int n = 1; len < max_len; n++) {
		for (int k = 2*(n-1); k >= n-1; k--) {
			str[len++] = str[k];
			if (len >= max_len) return;
		}
	}
}

#define SEED_LEN 8

int main() {
	char seed[SEED_LEN];
	int pass_start;
	int pass_len;
	FILE *fp = fopen("../inputs/08","r");
	if (fscanf(fp, "Seed: %s\nPassword start: %d\nPassword length: %d", seed, &pass_start, &pass_len) != 3) return 1;
	char *str = memory_map(sizeof(*str)*(pass_start+pass_len));
	memcpy(str,seed,SEED_LEN);
	//printf("%.8s\n",str);
	extend(str,SEED_LEN,pass_start+pass_len);
	for (int i = pass_start; i < pass_start+pass_len; i++) {
		putchar(str[i-1]);
	}
	putchar('\n');
}
