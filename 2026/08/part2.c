#include <stdio.h>
#include <string.h>
#include <math.h>

#define SEED_LEN 8

typedef unsigned long long ull;

char char_at_index(ull i, char *seed) {
	if (i <= SEED_LEN) return seed[i-1];
	i -= SEED_LEN;
	ull n = ceil((sqrt(8*(double)i + 1)-1)/2.0);
	return char_at_index(n+(n*(n+1))/2 - i,seed);
}

ull offset = 100000000000000;
//ull offset = 0;

int main() {
	char seed[SEED_LEN];
	int pass_start;
	int pass_len;
	FILE *fp = fopen("../inputs/08","r");
	if (fscanf(fp, "Seed: %s\nPassword start: %d\nPassword length: %d", seed, &pass_start, &pass_len) != 3) return 1;
	for (ull i = offset+pass_start; i < offset+pass_start+pass_len; i++) {
		putchar(char_at_index(i, seed));
	}
	putchar('\n');
}
