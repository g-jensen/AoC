#pragma once

#include <stdint.h>

typedef uint32_t display_t;
typedef uint8_t digit_t;

display_t mult(display_t display, digit_t a);
display_t append(display_t display, digit_t a);
display_t div(display_t display, digit_t a);
display_t replace(display_t display, digit_t a, digit_t b);
display_t oct(display_t display);
display_t bksp(display_t display);

display_t div_2(display_t display);
display_t replace_0_1(display_t display);
display_t replace_1_9(display_t display);
display_t mult_5(display_t display);

#define BUTTON_COUNT 9

extern display_t (*buttons[BUTTON_COUNT])(display_t);
