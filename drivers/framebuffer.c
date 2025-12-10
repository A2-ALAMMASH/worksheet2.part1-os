#include "framebuffer.h"

#define FB_ADDRESS 0x000B8000
#define FB_COLS    80
#define FB_ROWS    25

static volatile uint16_t *const fb = (uint16_t *)FB_ADDRESS;

static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
static uint8_t fb_color = 0x0F; /* white on black */

static uint16_t fb_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

void fb_set_color(uint8_t fg, uint8_t bg) {
    fb_color = (bg << 4) | (fg & 0x0F);
}

void fb_clear(void) {
    for (uint16_t y = 0; y < FB_ROWS; ++y) {
        for (uint16_t x = 0; x < FB_COLS; ++x) {
            fb[y * FB_COLS + x] = fb_entry(' ', fb_color);
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void fb_move(uint16_t x, uint16_t y) {
    if (x >= FB_COLS) {
        x = FB_COLS - 1;
    }
    if (y >= FB_ROWS) {
        y = FB_ROWS - 1;
    }
    cursor_x = x;
    cursor_y = y;
}

static void fb_newline(void) {
    cursor_x = 0;
    if (cursor_y + 1 < FB_ROWS) {
        cursor_y++;
    }
}

void fb_write_char(char c) {
    if (c == '\n') {
        fb_newline();
        return;
    }

    fb[cursor_y * FB_COLS + cursor_x] = fb_entry(c, fb_color);

    cursor_x++;
    if (cursor_x >= FB_COLS) {
        fb_newline();
    }
}

void fb_write_string(const char *s) {
    while (*s) {
        fb_write_char(*s++);
    }
}

void fb_write_dec(int value) {
    char buf[16];
    int i = 0;
    int neg = 0;

    if (value == 0) {
        fb_write_char('0');
        return;
    }

    if (value < 0) {
        neg = 1;
        value = -value;
    }

    while (value > 0 && i < (int)sizeof(buf) - 1) {
        int digit = value % 10;
        buf[i++] = (char)('0' + digit);
        value /= 10;
    }

    if (neg) {
        buf[i++] = '-';
    }

    while (i > 0) {
        fb_write_char(buf[--i]);
    }
}