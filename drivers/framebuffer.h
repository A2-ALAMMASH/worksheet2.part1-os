#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stdint.h>

void fb_clear(void);
void fb_set_color(uint8_t fg, uint8_t bg);
void fb_move(uint16_t x, uint16_t y);
void fb_write_char(char c);
void fb_write_string(const char *s);
void fb_write_dec(int value);

#endif