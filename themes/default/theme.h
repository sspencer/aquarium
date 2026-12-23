enum { HOLIDAY = 0 };
#define EXPORT_STORY "juggler"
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
static int edge_l(int ref_x) {
    return W < 360 ? (int)lround((double)ref_x * W / REF_W) : ref_x;
}
static int edge_r(int ref_x) {
    return W < 360 ? (int)lround((double)ref_x * W / REF_W) : W - (REF_W - ref_x);
}
static void background(int n, double p) {
    city_life(tank_clock, p);
    draw_shark(patrol(n), p);
    backstage();
    sunlight(p);
    coral(edge_l(91), floor_y(232), 63, p, 1);
    coral(edge_r(405), floor_y(234), 71, p + 1, 0);
    lantern(left_lantern_x(), (int)lround(water_y(75)), 17 * p);
    lantern(right_lantern_x(), (int)lround(water_y(93)), 19 * p);
    if (W >= 740)
        lantern(W / 2, (int)lround(water_y(82)), 15 * p + 1);
}
static void foreground(int n, double p) {
    coral(edge_l(49), floor_y(256), 52, p + .3, 0);
    coral(edge_r(436), floor_y(253), 47, p + 2, 1);
    anemone(edge_l(135), floor_y(244), p);
    anemone(edge_r(375), floor_y(242), p + 1);
    if (W >= 660) {
        coral(135 + (W - REF_W) / 5, floor_y(249), 44, p + 1.1, 1);
        int right_gap = (chest_x() + 36 + edge_r(375)) / 2;
        if (edge_r(375) - (chest_x() + 36) > 100)
            anemone(right_gap, floor_y(246), p + 2.2);
    }
    for (int x = 0; x < W; x += 9) {
        int h = 4 + (int)(abs(x - W / 2) * (long)REF_W / ((long)W * 17)) + (x * 23) % 9;
        oval(x, H, 13, h, INK);
        box(x - 3, H + 1 - h, 6, 1, 0x33284d);
    }
    int cx = chest_x();
    for (int i = 0; i < 4; i++) {
        int t = (n / 3 + i * 19) % 50;
        if (t < 7) {
            int r = 4 - abs(t - 3), x = cx - 24 + 13 * i, y = floor_y(222) - i % 2 * 18;
            box(x - r, y, r * 2 + 1, 1, 0xfff7b2);
            box(x, y - r, 1, r * 2 + 1, 0xffffff);
        }
    }
}
static void overlay_piers(void) {
}
static double crab_phase(int n, double p) {
    (void)n;
    return p + crab_offset;
}
static double crab_x(double p) {
    return (205 + 49 * sin(p + .4) + 6 * sin(5 * p)) * W / REF_W;
}
static void draw_hat(int x, int y, int d, int r, double p) {
    (void)x;
    (void)y;
    (void)d;
    (void)r;
    (void)p;
}
// Nobody dresses up down here. The holiday tank fills in these fittings.
static void dress(int kind, int x, int y, int d, int r, double p) {
    (void)kind;
    draw_hat(x, y, d, r, p);
}
static void red_nose(int x, int y, double p) {
    draw_hat(x, y, 1, 0, p);
}
static void snowfall(long clock, double p) {
    (void)clock;
    (void)p;
}
static int landmark_x(void) {
    return chest_x();
}
static int feast_x(void) {
    return W / 2;
}
#ifdef LIVE
static void draw_shark_hat(Shark s, double p) {
    (void)s;
    (void)p;
}
#endif
static void claw_pose(int *x, int *y, double p) {
    (void)x;
    (void)y;
    (void)p;
}
static void crab_decor(int n, double p) {
    (void)n;
    (void)p;
}

static void garden(double p) {
    kelp(edge_l(9), floor_y(250), 116, 3 * p, 0);
    milfoil(edge_l(40), floor_y(240), 92, 3 * p + .2);
    pennywort(edge_l(67), floor_y(244), 65, 2 * p);
    sword(edge_l(99), floor_y(254), 48, 3 * p);
    kelp(edge_l(126), floor_y(248), 30, 4 * p, 0);
    pennywort(edge_r(458), floor_y(247), 110, 3 * p + 2);
    kelp(edge_r(431), floor_y(248), 97, 3 * p + 1, 0);
    milfoil(edge_r(393), floor_y(250), 58, 4 * p);
    sword(edge_r(453), floor_y(254), 56, 2 * p + 1);
    sword(edge_l(26), floor_y(257), 41, 3 * p + 2);
    if (W >= 620) {
        int lg = 135 + (W - REF_W) / 6;
        int rg = (chest_x() + 36 + edge_r(393)) / 2;
        kelp(lg, floor_y(252), 54, 3 * p + .7, 0);
        sword(lg + 34, floor_y(255), 38, 2 * p + 1.4);
        milfoil(rg - 12, floor_y(248), 64, 3 * p + 1.8);
        pennywort(rg + 20, floor_y(250), 52, 2 * p + .5);
    }
    // Low carpet in the cracks along the stone floor.
    int start_x = edge_l(132), end_x = edge_r(342);
    for (int i = 0; start_x + i * 14 <= end_x; i++) {
        int x = start_x + i * 14;
        int y = floor_y(264) - (int)(abs(W / 2 - x) * (long)REF_W / ((long)W * 21));
        for (int j = -5; j <= 5; j++) {
            int h = 4 + (i * 31 + j * j) % 8 + 3 * sin(i * 1.7);
            int u = x + 2 * j + lround(2 * sin(4 * p + i + .4 * j));
            oval(u, y - h / 2, 2, 1 + h / 2, 0x0a5645);
            box(u - 1, y - h, 2, 3, 0x49af61);
            dot(u, y - h, 0xb2d95d);
        }
    }
}

static void side_swimmer(int x, int y, double p, int right, int variant, int kind) {
    (void)kind;
    jelly(x, y, (right ? 15 : 17) * p, variant);
}

static void draw_flounder(int n) {
    int slot = flounder.spot % 3;
    int x = slot == 0 ? (int)lround(W * 0.56)
            : slot == 1 ? (int)lround(W * 0.37)
                        : (int)lround(W * 0.67);
    int y = slot == 0 ? floor_y(248) : slot == 1 ? floor_y(250) : floor_y(251);
    render_flounder(n, x, y, 0x262240, 0x4c476b, 0x827ea3);
}
