// Pixel primitives and the shared RGB24 canvas.
#include <math.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The live tank stretches the 30-second cycle, which slows every motion without dropping frames.
#ifdef LIVE
enum { CALM = 2 };
#else
enum { CALM = 1 };
#endif
enum { REF_W = 480, REF_H = 270, FRAMES = 900 * CALM, INK = 0x0c0b20 };
typedef uint32_t Color;
static int W = REF_W, H = REF_H;
static unsigned char *screen, *backdrop, *deep, *opening, *front_mask;
static int *ray_buf;
static const double tau = 6.283185307179586;
static unsigned seed = 42;
static int pick(unsigned limit) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) % limit;
}
static inline unsigned char *px(unsigned char *buf, int x, int y) {
    return buf + ((size_t)y * W + x) * 3;
}
static inline unsigned char *mask_px(unsigned char *buf, int x, int y) {
    return buf + (size_t)y * W + x;
}
static inline size_t frame_bytes(void) {
    return (size_t)W * H * 3;
}
static inline size_t mask_bytes(void) {
    return (size_t)W * H;
}
static inline int water_h(void) {
    return H > 105 ? H - 45 : 60;
}
static inline double water_y(double y) {
    return y * water_h() / 225.0;
}
static inline int floor_y(int ref_y) {
    return H - (REF_H - ref_y);
}
static void free_canvas(void) {
    free(screen);
    free(backdrop);
    free(deep);
    free(opening);
    free(front_mask);
    free(ray_buf);
    screen = backdrop = deep = opening = front_mask = NULL;
    ray_buf = NULL;
}
static int resize_canvas(int w, int h) {
    if (w < 64 || h < 64)
        return 0;
    size_t rgb = (size_t)w * h * 3;
    size_t mask = (size_t)w * h;
    size_t rays = (size_t)(w + h + 16) * sizeof *ray_buf;
    unsigned char *ns = malloc(rgb), *nb = malloc(rgb), *nd = malloc(rgb);
    unsigned char *no = malloc(mask), *nf = calloc(mask, 1);
    int *nr = malloc(rays);
    if (!ns || !nb || !nd || !no || !nf || !nr) {
        free(ns);
        free(nb);
        free(nd);
        free(no);
        free(nf);
        free(nr);
        return 0;
    }
    free_canvas();
    screen = ns;
    backdrop = nb;
    deep = nd;
    opening = no;
    front_mask = nf;
    ray_buf = nr;
    W = w;
    H = h;
    return 1;
}
static void ensure_canvas(void) {
    if (!screen && !resize_canvas(W, H)) {
        fprintf(stderr, "Out of memory allocating %dx%d canvas\n", W, H);
        exit(1);
    }
}
static double sprite_haze;
// Water absorbs reds first. Mix distant objects toward the deep blue water.
static void submerged(unsigned char *rgb, double amount) {
    rgb[0] = rgb[0] * (1 - amount) + 5 * amount;
    rgb[1] = rgb[1] * (1 - amount) + 39 * amount;
    rgb[2] = rgb[2] * (1 - amount) + 70 * amount;
}

static void dot(int x, int y, Color c) {
    if ((unsigned)x >= (unsigned)W || (unsigned)y >= (unsigned)H)
        return;
    unsigned char *p = px(screen, x, y);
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
            if ((unsigned)(x + i) >= (unsigned)W || (unsigned)(y + j) >= (unsigned)H)
                continue;
            double a = 1. - (double)(i * i + j * j) / (r * r);
            if (a <= 0)
                continue;
            unsigned char *p = px(screen, x + i, y + j);
            for (int k = 0; k < 3; k++) {
                int v = p[k] + a * a * ((tint >> (16 - 8 * k)) & 255);
                p[k] = v > 255 ? 255 : v;
            }
        }
}
