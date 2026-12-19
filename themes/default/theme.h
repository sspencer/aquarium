#include "fish.h"
#include "tank.h"
#include "shark.h"

#ifdef LIVE
static void next_event(void) {
    schedule_visit();
}
#endif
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

static void garden(double p) {
    kelp(9, 250, 116, 3 * p, 0);
    milfoil(40, 240, 92, 3 * p + .2);
    pennywort(67, 244, 65, 2 * p);
    sword(99, 254, 48, 3 * p);
    kelp(126, 248, 30, 4 * p, 0);
    pennywort(458, 247, 110, 3 * p + 2);
    kelp(431, 248, 97, 3 * p + 1, 0);
    milfoil(393, 250, 58, 4 * p);
    sword(453, 254, 56, 2 * p + 1);
    sword(26, 257, 41, 3 * p + 2);
    // Low carpet in the cracks along the stone floor.
    for (int i = 0; i < 16; i++) {
        int x = 132 + i * 14, y = 264 - abs(240 - x) / 21;
        for (int j = -5; j <= 5; j++) {
            int h = 4 + (i * 31 + j * j) % 8 + 3 * sin(i * 1.7);
            int u = x + 2 * j + lround(2 * sin(4 * p + i + .4 * j));
            oval(u, y - h / 2, 2, 1 + h / 2, 0x0a5645);
            box(u - 1, y - h, 2, 3, 0x49af61);
            dot(u, y - h, 0xb2d95d);
        }
    }
}

static void jelly(int x, int y, double p) {
    glow(x, y, 25, 0x371355);
    for (int k = -2; k <= 2; k++)
        for (int j = 0; j < 15 + 3 * sin(p + k); j++) {
            int u = x + 3 * k + 2 * sin(p + j * .37 + k);
            box(u - 1, y + j, 3, 2, INK);
            dot(u, y + j, k % 2 ? 0xf77dff : 0xa66cfa);
        }
    int w = 11 + round(sin(p));
    oval(x, y - 3, w, 9, INK);
    oval(x, y - 3, w - 2, 7, 0x9551db);
    oval(x, y - 5, w - 4, 5, 0xff88ed);
    box(x - 4, y - 9, 4, 2, 0xffdeff);
    box(x - w, y, 2 * w + 1, 4, INK);
    box(x - w + 1, y + 1, 2 * w - 1, 2, 0xff9ffd);
    for (int i = -1; i <= 1; i += 2)
        box(x + i * 4, y - 5, 2, 4, INK);
}

static void side_swimmer(int x, int y, double p, int right) {
    jelly(x, y, (right ? 15 : 17) * p);
}
