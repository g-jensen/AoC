#include "core.h"

#include <stddef.h>
#include <stdio.h>

#define MAX_DISPLAY 999

extern display_t (*buttons[BUTTON_COUNT])(display_t);

int main() {
	uint8_t displays[MAX_DISPLAY+1] = {};
	size_t total = 0;
	for (int i = 0; i < BUTTON_COUNT; i++) {
		display_t display_i = buttons[i](0);
		if (displays[display_i] == 0) {
			displays[display_i] = 1;
			total += display_i;
		}
		for (int j = 0; j < BUTTON_COUNT; j++) {
			display_t display_j = buttons[j](display_i);
			if (displays[display_j] == 0) {
				displays[display_j] = 1;
				total += display_j;
			}
			for (int k = 0; k < BUTTON_COUNT; k++) {
				display_t display_k = buttons[k](display_j);
				if (displays[display_k] == 0) {
					displays[display_k] = 1;
					total += display_k;
				}
			}
		}
	}
	printf("%ld\n",total);
}
