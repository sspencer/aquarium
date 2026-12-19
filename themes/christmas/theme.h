#include "fish.h"
#include "tank.h"
#include "decor.h"
#include "sleigh.h"

static double crab_x(double p) {
    return 169 + 61 * fmin(1, 1.55 * (1 - cos(p)) / 2);
}

static void setup(void) {
    scenery();
}
static void background(int n, double p) {
    current(p);
    sleigh_pass(n, p);
    ripples(p);
    sunlight(p);
    garland(p);
    sand_shadow(crab_x(p), 243, 24, 6, .85);
}
static void foreground(int n, double p) {
    (void)n;
    anemone(135, 244, p);
    anemone(365, 242, p + 1);
    holiday_reef(p);
}
static Point adjust_path(Point pos, int n, int type) {
    (void)n;
    (void)type;
    return pos;
}
static void draw_hat(int x, int y, int d, int r, double p) {
    santa(x, y, d, r, p);
}
static double lid_height(double p) {
    double lift = fmin(1, fmax(0, (-cos(p) - .55) * 3.8));
    return lift * lift * (3 - 2 * lift);
}
static void crab_decor(double p) {
    surprise(lid_height(p), p);
}
static void claw_pose(int *x, int *y, double p) {
    double grab = fmin(1, fmax(0, (-cos(p) - .34) * 6)), lift = lid_height(p);
    *y = lround(*y * (1 - grab) + (220 - 6 * lift) * grab);
    *x -= lround(4 * lift);
}
