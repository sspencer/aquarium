#include "fish.h"
#include "tank.h"
#include "shark.h"

static void setup(void) {
    scenery();
    schedule_visit();
}
static void background(int n, double p) {
    draw_shark(patrol(n), p);
    sunlight(p);
    coral(91, 232, 63, p, 1);
    coral(405, 234, 71, p + 1, 0);
    lantern(107, 75, 17 * p);
    lantern(372, 93, 19 * p);
}
static void foreground(int n, double p) {
    coral(49, 256, 52, p + .3, 0);
    coral(436, 253, 47, p + 2, 1);
    anemone(135, 244, p);
    anemone(375, 242, p + 1);
    for (int x = 0; x < W; x += 9) {
        int h = 4 + abs(x - 240) / 17 + (x * 23) % 9;
        oval(x, 270, 13, h, INK);
        box(x - 3, 271 - h, 6, 1, 0x33284d);
    }
    for (int i = 0; i < 4; i++) {
        int t = (n / 3 + i * 19) % 50;
        if (t < 7) {
            int r = 4 - abs(t - 3), x = 303 + 13 * i, y = 222 - i % 2 * 18;
            box(x - r, y, r * 2 + 1, 1, 0xfff7b2);
            box(x, y - r, 1, r * 2 + 1, 0xffffff);
        }
    }
}
static void overlay_piers(void) {
}
static double crab_x(double p) {
    return 205 + 49 * sin(p + .4) + 6 * sin(5 * p);
}
static void draw_hat(int x, int y, int d, int r, double p) {
    (void)x;
    (void)y;
    (void)d;
    (void)r;
    (void)p;
}
static void claw_pose(int *x, int *y, double p) {
    (void)x;
    (void)y;
    (void)p;
}
static void crab_decor(double p) {
    (void)p;
}
static Point adjust_path(Point pos, int n, int type) {
    Shark shark = patrol(n);
    if (shark.d) {
        Point nose = {shark.x + 60 * shark.d, shark.y};
        pos.y += encounter(pos, nose, 125) * (type == 2 ? 35 : 19) * tanh((pos.y - 158) / 12);
    }
    return pos;
}
