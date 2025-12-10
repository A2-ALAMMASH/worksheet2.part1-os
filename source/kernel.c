#include <stdint.h>
#include "../drivers/framebuffer.h"

int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

int max_of_three(int a, int b, int c) {
    int max = a;
    if (b > max) max = b;
    if (c > max) max = c;
    return max;
}

int min_of_three(int a, int b, int c) {
    int min = a;
    if (b < min) min = b;
    if (c < min) min = c;
    return min;
}

void kernel_main(void) {
    int s  = sum_of_three(1, 2, 3);
    int mx = max_of_three(10, 20, 5);
    int mn = min_of_three(-3, 7, 2);

    fb_set_color(0x0A, 0x00);        /* light green on black */
    fb_clear();
    fb_move(0, 0);

    fb_write_string("Tiny OS kernel is running.\n");
    fb_write_string("Framebuffer driver test:\n\n");

    fb_set_color(0x0F, 0x00);        /* white on black */

    fb_write_string("sum_of_three(1, 2, 3) = ");
    fb_write_dec(s);
    fb_write_string("\n");

    fb_write_string("max_of_three(10, 20, 5) = ");
    fb_write_dec(mx);
    fb_write_string("\n");

    fb_write_string("min_of_three(-3, 7, 2) = ");
    fb_write_dec(mn);
    fb_write_string("\n");

    fb_write_string("\nDone. Halting CPU...\n");

    for (;;) {
        __asm__ __volatile__("hlt");
    }
}