#ifndef KERNEL_KEYBOARD_H
#define KERNEL_KEYBOARD_H
#include <stdbool.h>

void keyboard_handler(void);
bool keyboard_buffer_empty(void);
void keyboard_buffer_put(char c);
char keyboard_buffer_get(void);
char keyboard_getchar(void);

#endif