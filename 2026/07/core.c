#include "core.h"

#include <sys/mman.h>
#include <stdlib.h>

void* memory_map(size_t len) {
    return mmap(NULL, len, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
}

char* read_instructions(FILE* fp, size_t *len) {
	fseek(fp, 0, SEEK_END);
	*len = ftell(fp);
	fseek(fp, 0, SEEK_SET);
	char *instructions = memory_map(sizeof(*instructions)*(*len));
	if (fread(instructions, sizeof(*instructions), *len, fp) != (*len)) exit(1);
	instructions[*len] = '\0';
	return instructions;
}
