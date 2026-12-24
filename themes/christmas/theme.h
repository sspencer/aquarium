enum { HOLIDAY = 1 };
#define EXPORT_STORY "hook"
#include "fish.h"
#include "tank.h"
#include "decor.h"
#include "sleigh.h"
#include "wildlife.h"

// The crab reaches the parcel after it lands, even when live events pause.
static double crab_phase(int n, double p) {
    (void)p;
    return tau * (event_time(n) - 230 * CALM) / FRAMES;
}
static double crab_x(double p) {
    return (W / 2 - 71) + 61 * fmin(1, 1.55 * (1 - cos(p)) / 2);
}

#ifdef LIVE
static void next_event(void) {}
#endif
static void new_scene(void) {
    // The crab and its parcel need the middle of the floor.
    static const double sites[] = {.24, .36, .65, .77};
    roll_scene(sites, 4, 0);
}
static void setup(void) {
    new_scene();
    scenery();
}
static void background(int n, double p) {
    aurora(p);
    twinkle(tank_clock);
    draw_giant(p);
    sleigh_pass(n, tau * n / FRAMES);
    backstage();
    sunlight(p);
    garland(p);
    train(tank_clock);
    sand_shadow(crab_x(crab_phase(n, p)), floor_y(243), 24, 6, .85);
}
static void foreground(int n, double p) {
    (void)n;
    int ax = W < 380 ? W - 55 : W - 129;
    sand_shadow(ax, floor_y(246), 22, 5, .85);
    anemone(ax, floor_y(245), p + 1);
    holiday_reef(p);
}
static void draw_hat(int x, int y, int d, int r, double p) {
    santa(x, y, d, r, p);
}
#ifdef LIVE
static void draw_shark_hat(Shark s, double p) {
    santa(s.x + s.d * 44, s.y - 14, s.d, 11, p);
}
#endif
static int landmark_x(void) {
    return xedge_l(68);
}
static int feast_x(void) {
    return W / 2;
}
static void dress(int kind, int x, int y, int d, int r, double p) {
    if (kind % 3 == 1)
        antlers(x, y, d, r);
    else if (kind % 3 == 2)
        elf_cap(x, y, d, r, p);
    else
        santa(x, y, d, r, p);
}
static void red_nose(int x, int y, double p) {
    double pulse = .5 + .5 * sin(30 * p);
    glow(x, y, 7 + lround(4 * pulse), (Color)(90 + 110 * pulse) << 16);
    oval(x, y, 2, 2, 0xff2438);
    dot(x - 1, y - 1, 0xffd0c0);
}
static double lid_height(double p) {
    double lift = fmin(1, fmax(0, (-cos(p) - .68) * 4.5));
    return lift * lift * (3 - 2 * lift);
}
static void crab_decor(int n, double p) {
    if (n < DROP_FRAME)
        return;
    double t = ease((n - DROP_FRAME) / (double)(LAND_FRAME - DROP_FRAME));
    double release = tau * DROP_FRAME / FRAMES;
    int start = sleigh_x(DROP_FRAME);
    int top = lround(water_y(113)) + lround(9 * sin(3 * release) + 2 * sin(9 * release)) + 20;
    int x = lround(start + (W / 2 + 17 - start) * t + 9 * sin(tau * t));
    int y = lround(top + (floor_y(242) - top) * t + 65 * ease((n - 840 * CALM) / (60. * CALM)));
    surprise(x, y, lid_height(p), p);
}
static void claw_pose(int *x, int *y, double p) {
    double grab = fmin(1, fmax(0, (-cos(p) - .55) * 8)), lift = lid_height(p);
    *y = lround(*y * (1 - grab) + (floor_y(220) - 6 * lift) * grab);
    *x -= lround(4 * lift);
}

static void draw_flounder(int n) {
    int slot = flounder.spot % 3;
    int x, y;
    if (slot == 0) {
        x = W / 2 + (W < 340 ? 44 : 58);
        y = floor_y(248);
    } else if (slot == 1) {
        x = W / 2 - (W < 340 ? 52 : 94);
        y = floor_y(249);
    } else {
        x = W / 2 + (W < 340 ? 34 : 96);
        y = floor_y(256);
    }
    render_flounder(n, x, y, 0x5c6e62, 0xa2b384, 0xebe0a4);
}
