// Pixel primitives and the shared RGB24 canvas.
#include "aquarium.h"

int W = REF_W, H = REF_H;
unsigned char *screen, *backdrop, *deep, *opening, *front_mask;
int *ray_buf;
unsigned seed = 42;
int pick(unsigned limit) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) % limit;
}
void free_canvas(void) {
    free(screen);
    free(backdrop);
    free(deep);
    free(opening);
    free(front_mask);
    free(ray_buf);
    screen = backdrop = deep = opening = front_mask = NULL;
    ray_buf = NULL;
}
int resize_canvas(int w, int h) {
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
void ensure_canvas(void) {
    if (!screen && !resize_canvas(W, H)) {
        fprintf(stderr, "Out of memory allocating %dx%d canvas\n", W, H);
        exit(1);
    }
}
double sprite_haze;
// Water absorbs reds first. Mix distant objects toward the deep blue water.
void submerged(unsigned char *rgb, double amount) {
    rgb[0] = rgb[0] * (1 - amount) + 5 * amount;
    rgb[1] = rgb[1] * (1 - amount) + 39 * amount;
    rgb[2] = rgb[2] * (1 - amount) + 70 * amount;
}

void dot(int x, int y, Color c) {
    if ((unsigned)x >= (unsigned)W || (unsigned)y >= (unsigned)H)
        return;
    unsigned char *p = px(screen, x, y);
    p[0] = c >> 16;
    p[1] = c >> 8;
    p[2] = c;
    if (sprite_haze > 0)
        submerged(p, sprite_haze);
}
void box(int x, int y, int w, int h, Color c) {
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
    int x1 = x + w > W ? W : x + w, y1 = y + h > H ? H : y + h;
    if (x0 >= x1 || y0 >= y1)
        return;
    unsigned char rgb[3] = {c >> 16, c >> 8, c};
    if (sprite_haze > 0)
        submerged(rgb, sprite_haze);
    for (int j = y0; j < y1; j++) {
        unsigned char *p = px(screen, x0, j);
        for (int i = x0; i < x1; i++, p += 3) {
            p[0] = rgb[0];
            p[1] = rgb[1];
            p[2] = rgb[2];
        }
    }
}
void oval(int x, int y, int w, int h, Color c) {
    if (h == 0) {
        box(x - w, y, 2 * w + 1, 1, c);
        return;
    }
    for (int j = -h; j <= h; j++) {
        int r = (int)(w * sqrt(1. - (double)(j * j) / (h * h)));
        box(x - r, y + j, 2 * r + 1, 1, c);
    }
}
void glow(int x, int y, int r, Color tint) {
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
