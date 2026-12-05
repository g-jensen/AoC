#include "core.h"

#include <stddef.h>
#include <stdio.h>

#define MAX_DISPLAY 999

extern display_t (*buttons[BUTTON_COUNT])(display_t);

int main() {
	display_t displays[MAX_DISPLAY+1] = {};
	for (int i = 0; i < BUTTON_COUNT; i++) {
		display_t display_i = buttons[i](0);
		displays[display_i] = 1;
		for (int j = 0; j < BUTTON_COUNT; j++) {
			display_t display_j = buttons[j](display_i);
			displays[display_j] = 1;
			for (int k = 0; k < BUTTON_COUNT; k++) {
				display_t display_k = buttons[k](display_j);
				displays[display_k] = 1;
			}
		}
	}
	size_t total = 0;
	for (int i = 0; i < MAX_DISPLAY+1; i++) {
		if (displays[i] == 1) total += i;
	}
	printf("%ld\n",total);
}
