// Pixel primitives and the shared RGB24 canvas.
#include <math.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { W = 480, H = 270, FRAMES = 900, INK = 0x0c0b20 };
typedef uint32_t Color;
static unsigned char screen[H][W][3], backdrop[H][W][3];
static const double tau = 6.283185307179586;
static unsigned seed = 42;
static int pick(unsigned limit) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) % limit;
}
static double sprite_haze;
// Water absorbs reds first. Mix distant objects toward the deep blue water.
static void submerged(unsigned char *rgb, double amount) {
    rgb[0] = rgb[0] * (1 - amount) + 5 * amount;
    rgb[1] = rgb[1] * (1 - amount) + 39 * amount;
    rgb[2] = rgb[2] * (1 - amount) + 70 * amount;
}

static void dot(int x, int y, Color c) {
    if ((unsigned)x >= W || (unsigned)y >= H)
        return;
    unsigned char *p = screen[y][x];
    p[0] = c >> 16;
    p[1] = c >> 8;
    p[2] = c;
    if (sprite_haze > 0)
        submerged(p, sprite_haze);
}
static void box(int x, int y, int w, int h, Color c) {
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            dot(i, j, c);
}
static void oval(int x, int y, int w, int h, Color c) {
    if (h == 0) {
        box(x - w, y, 2 * w + 1, 1, c);
        return;
    }
    for (int j = -h; j <= h; j++) {
        int r = (int)(w * sqrt(1. - (double)(j * j) / (h * h)));
        box(x - r, y + j, 2 * r + 1, 1, c);
    }
}
static void glow(int x, int y, int r, Color tint) {
    for (int j = -r; j <= r; j++)
        for (int i = -r; i <= r; i++) {
            if ((unsigned)(x + i) >= W || (unsigned)(y + j) >= H)
                continue;
            double a = 1. - (double)(i * i + j * j) / (r * r);
            if (a <= 0)
                continue;
            unsigned char *p = screen[y + j][x + i];
            for (int k = 0; k < 3; k++) {
                int v = p[k] + a * a * ((tint >> (16 - 8 * k)) & 255);
                p[k] = v > 255 ? 255 : v;
            }
        }
}
static unsigned char deep[H][W][3], opening[H][W];
