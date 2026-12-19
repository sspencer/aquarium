#include <time.h>
// Only untouched deep water can receive shark pixels. All arches, columns,
// ruins and the brightly lit foreground remain between the two habitats.
typedef struct {
    int x, y, d;
} Shark;
// Sample once per render, independently of the deterministic scenery.
static struct {
    int start, duration, direction, depth;
} visit;
static void schedule_visit(void) {
    const char *fixed = getenv("SHARK_SEED");
    struct timespec now = {0};
    timespec_get(&now, TIME_UTC);
    unsigned saved = seed;
    seed = fixed ? (unsigned)strtoul(fixed, NULL, 10) : (unsigned)(now.tv_sec ^ now.tv_nsec);
    unsigned chosen = seed;
    visit.duration = 420 + pick(46);
    visit.start = 55 + pick(FRAMES - 110 - visit.duration);
    visit.direction = pick(2) ? 1 : -1;
    visit.depth = 125 + pick(22);
    seed = saved;
    fprintf(stderr, "SHARK_SEED=%u, patrol %.1f to %.1f seconds, facing %s\n", chosen,
            visit.start / 30., (visit.start + visit.duration) / 30.,
            visit.direction > 0 ? "right" : "left");
}
static Shark patrol(int n) {
    double t = (n - visit.start) / (double)visit.duration;
    if (t < 0 || t >= 1)
        return (Shark){-500, 0, 0};
    double drift = t + .026 * sin(tau * t);
    return (Shark){W / 2 + visit.direction * (int)lround((W + 240) * (drift - .5)),
                   (int)lround(water_y(visit.depth)) +
                       (int)lround(10 * sin(tau * t) + 2 * sin(4 * tau * t)),
                   visit.direction};
}
static void shadow_pixel(Shark s, int u, int v, Color c) {
    int x = s.x + s.d * u, y = s.y + v;
    if ((unsigned)x < (unsigned)W && (unsigned)y < (unsigned)H && *mask_px(opening, x, y))
        dot(x, y, c);
}
static void draw_shark(Shark s, double p) {
    if (!s.d)
        return;
    const Color dark = 0x071831, back = 0x0c2240, rim = 0x25506a;
    // Longitudinal stations from the caudal peduncle to the snout.
    static const int section[][3] = {{-73, -4, 3},  {-56, -6, 5},  {-35, -12, 9}, {-10, -18, 15},
                                     {12, -20, 19}, {34, -18, 18}, {52, -13, 14}, {67, -7, 10},
                                     {78, -3, 3},   {81, 0, 1}};
    double beat = 13 * p + .4 * sin(4 * p);
    int sway = lround(5 * sin(beat));
    for (int v = -38; v <= 26; v++) {
        double t = v < 0 ? -v / 38. : v / 26.;
        int lead = lround(-67 - t * t * (v < 0 ? 34 : 24) + t * 5 * cos(beat));
        int width = lround((1 - t) * (14 + 11 * t));
        for (int j = 0; j <= width; j++)
            shadow_pixel(s, lead - j, v + sway, j ? dark : back);
    }
    for (int j = 0; j < 32; j++) {
        int left = -21 - j / 4, right = 16 - j * 4 / 3;
        for (int u = left; u <= right; u++)
            shadow_pixel(s, u, -14 - j, u == right ? rim : back);
    }
    for (int k = 1; k < 10; k++) {
        const int *a = section[k - 1], *b = section[k];
        for (int u = a[0]; u <= b[0]; u++) {
            double t = (u - a[0]) / (double)(b[0] - a[0]);
            int top = lround(a[1] + t * (b[1] - a[1]));
            int bottom = lround(a[2] + t * (b[2] - a[2]));
            int offset = u < 0 ? lround(sway * u * u / 5329.) : 0;
            for (int v = top; v <= bottom; v++) {
                Color c = v == top ? rim : v < top + 5 ? back : dark;
                if (v > bottom * .54 && u > -47)
                    c = 0x1c3e56;
                shadow_pixel(s, u, v + offset, c);
            }
        }
    }
    for (int j = 0; j < 27; j++)
        for (int u = 0; u < 26 - j; u++)
            shadow_pixel(s, 3 - j + u, 9 + j, dark);
    for (int k = 0; k < 3; k++)
        for (int j = -6; j < 8; j++)
            shadow_pixel(s, 32 + 4 * k + j * j / 19, j, 0x20405b);
    for (int j = 0; j < 26; j++) {
        int y = 3 + j / 5;
        for (int v = 0; v <= j * (26 - j) / 34; v++)
            shadow_pixel(s, 49 + j, y + v, v == 0 && j % 4 < 2 ? 0x7495a2 : 0x040e23);
    }
    // A narrow amber eye catches light just below the brow.
    for (int j = 0; j < 7; j++) {
        shadow_pixel(s, 51 + j, -5 + j / 3, 0xff7133);
        if (j > 1 && j < 6)
            shadow_pixel(s, 51 + j, -4 + j / 3, 0xffdc78);
    }
}
