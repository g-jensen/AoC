#include "core.h"

display_t mult(display_t display, digit_t a) {
	return display * a;
}

display_t append(display_t display, digit_t a) {
	return (display * 10) + a;
}

display_t div(display_t display, digit_t a) {
	return display / a;
}

display_t replace(display_t display, digit_t a, digit_t b) {
	if (a == 0 && display == 0) return b;
	display_t display_copy = display;
	display_t factor = 1;
	while (display != 0) {
		if (display % 10 == a) {
			display_copy += (b-a)*factor;
		}
		display /= 10;
		factor *= 10;
	}
	return display_copy;
}

display_t oct(display_t display) {
	display_t octal_display = 0;
	display_t factor = 1;
	while (display != 0) {
		octal_display += (display % 8)*factor;
		display /= 8;
		factor *= 10;
	}
	return octal_display;
}

display_t bksp(display_t display) {
	return display / 10;
}

display_t div_2(display_t display) { return div(display,2); }
display_t replace_0_1(display_t display) { return replace(display,0,1); }
display_t replace_1_9(display_t display) { return replace(display,1,9); }
display_t mult_5(display_t display) { return mult(display,5); }
display_t append_2(display_t display) { return append(display,2); }
display_t append_9(display_t display) { return append(display,9); }
display_t mult_8(display_t display) { return mult(display,8); }

display_t (*buttons[BUTTON_COUNT])(display_t) = {div_2, replace_0_1, replace_1_9, bksp, mult_5, append_2, append_9, mult_8, oct};

