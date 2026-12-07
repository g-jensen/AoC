#pragma once

#include <stdio.h>
#include <stddef.h>

#define STR_(x) #x
#define STR(x)  STR_(x)

#define MAX_LABEL_LEN 8

typedef struct {
	int x;
	int y;
} vec2_t;

char* read_instructions(FILE* fp, size_t *len);
