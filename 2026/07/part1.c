// Can't be bothered to do non-recursive version...

#include <stddef.h>
#include <stdio.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <string.h>

#define STR_(x) #x
#define STR(x)  STR_(x)

#define MAX_LABEL_LEN 8

typedef struct {
	int x;
	int y;
} vec2_t;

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

char* find_label_location(char *label, char *instructions, size_t len) {
	int label_idx = 0;
	int match = 1;
	for (size_t i = 0; i < len; i++) {
		if (match && label[label_idx] == '\0' && instructions[i] == ' ') {
			return &instructions[i+4];
		}
		if (!match && instructions[i] == '\n') {
			match = 1;
			label_idx = 0;
			continue;
		}
		if (instructions[i] != label[label_idx]) {
			match = 0;
		} else {
			label_idx++;
		}
	}
	return NULL;
}

vec2_t eval(char *label, char *instructions, size_t len);

vec2_t eval_location(char *location, char *instructions, size_t len) {
	if (strncmp(location, "at", 2) == 0) {
		int x,y;
		sscanf(location+2, "%d,%d", &x, &y);
		return (vec2_t){.x=x,.y=y};
	} else if (strncmp(location, "between", 7) == 0) {
		char x[MAX_LABEL_LEN+1];
		char y[MAX_LABEL_LEN+1];
		sscanf(location+7, "%"STR(MAX_LABEL_LEN)"s and %"STR(MAX_LABEL_LEN)"s", x, y);
		vec2_t v = eval(x, instructions, len);
		vec2_t w = eval(y, instructions, len);
		return (vec2_t){.x=(v.x+w.x)/2,.y=(v.y+w.y)/2};
	} else {
		int dx,dy;
		char x[MAX_LABEL_LEN+1];
		sscanf(location, "%d,%d from %"STR(MAX_LABEL_LEN)"s", &dx, &dy, x);
		vec2_t v = eval(x, instructions, len);
		return (vec2_t){.x=v.x+dx,.y=v.y+dy};
	}
}

vec2_t eval(char *label, char *instructions, size_t len) {
	char *location = find_label_location(label, instructions, len);
	return eval_location(location, instructions, len);
}

int main() {
	FILE *fp = fopen("../inputs/07","r");
	size_t len;
	char *instructions = read_instructions(fp, &len);	
	fclose(fp);
	vec2_t pos = eval("SHOVEL", instructions, len);
	printf("%d,%d\n",pos.x,pos.y);
}
