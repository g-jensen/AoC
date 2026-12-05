#include "core.h"

#include <stddef.h>
#include <stdio.h>

#define MAX_DISPLAY 9999

extern display_t (*buttons[BUTTON_COUNT])(display_t);

#define STACK_SIZE 5000

typedef struct {
	display_t buf[STACK_SIZE];
	int len;
} display_stack_t;

int main() {
	uint8_t displays[MAX_DISPLAY+1] = {};
	displays[0] = 1;

	display_stack_t stack;
	stack.buf[0] = 0;
	stack.len = 1;

	size_t total = 0;

	while (0 < stack.len) {
		display_t top = stack.buf[stack.len-1];
		uint8_t added = 0;
		for (int i = 0; i < BUTTON_COUNT; i++) {
			display_t d = buttons[i](top);
			if (d > MAX_DISPLAY || displays[d] == 1) continue;
			stack.buf[stack.len++] = d;
			if (stack.len >= STACK_SIZE) return 1;
			displays[d] = 1;
			total += d;
			added = 1;
		}
		if (!added) stack.len--;
	}

	printf("%ld\n",total);
}
