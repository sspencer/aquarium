// Slow company: distant giants, a garden eel colony and pulsing plankton.
static struct {
    int kind, dir, timer; // The timer counts down between visits and rests at zero during one.
    double x, y;
} giant = {.timer = 1};
enum { WHALE, MANTA, SHOAL, GIANT_REACH = 190 };
static double eels_out = 1;

// Shade the open water only, so arches and pillars pass in front. Overlaps do not darken twice.
static void far_pixel(int x, int y, double shade) {
    if ((unsigned)x >= (unsigned)W || (unsigned)y >= (unsigned)H || !*mask_px(opening, x, y))
        return;
    for (int k = 0; k < 3; k++)
        px(screen, x, y)[k] = fmin(255, px(deep, x, y)[k] * shade);
}

static void distant_whale(int x, int y, int d, double p) {
    // Tail stock to snout: position, back and belly.
    static const int section[][3] = {{-118, -2, 2}, {-90, -6, 5},  {-55, -14, 11}, {-15, -21, 21},
                                     {25, -24, 29}, {65, -21, 28}, {100, -14, 20}, {122, -6, 11},
                                     {130, 0, 3}};
    double beat = 9 * p;
    for (int k = 1; k < 9; k++) {
        const int *a = section[k - 1], *b = section[k];
        for (int u = a[0]; u < b[0]; u++) {
            double t = (double)(u - a[0]) / (b[0] - a[0]);
            int bend = u < 0 ? lround(9 * sin(beat) * u * u / 13924.) : 0;
            int top = lround(a[1] + t * (b[1] - a[1])), bottom = lround(a[2] + t * (b[2] - a[2]));
            for (int v = top; v <= bottom; v++) {
                int groove = u > 40 && v > 6 && (v + u / 12) % 4 == 0;
                far_pixel(x + d * u, y + v + bend,
                          v < top + 2     ? .84
                          : groove        ? .72
                          : v > bottom - 5 ? .92
                                           : .56);
            }
        }
    }
    int tail = lround(9 * sin(beat) + 5 * cos(beat));
    for (int s = -1; s <= 1; s += 2)
        for (int j = 0; j < 30; j++)
            for (int i = 0; i <= 8 - j / 4; i++)
                far_pixel(x - d * (114 + j * 2 / 3 + i), y + tail + s * j * 2 / 3 - j * j / 90, .5);
    for (int j = 0; j < 58; j++)
        for (int i = 0; i <= 11 * (58 - j) / 58 + 1; i++)
            far_pixel(x + d * (62 - j * 4 / 5 - i), y + 20 + lround(j * (.5 + .16 * sin(beat + 1))),
                      i ? .46 : .8);
    for (int i = 0; i < 12; i++)
        far_pixel(x - d * (38 + i), y - 18 - (12 - i) / 3, .56);
    far_pixel(x + d * 100, y + 5, 1.9);
    far_pixel(x + d * 101, y + 5, 1.9);
}

static void manta(int x, int y, int d, double p) {
    double beat = 16 * p;
    for (int s = -1; s <= 1; s += 2) {
        int span = lround(56 * (.78 + .2 * sin(beat + .4 * s)));
        for (int j = 0; j <= span; j++) {
            double t = (double)j / span;
            int lead = lround(30 - 36 * pow(t, 1.4)), trail = lround(-24 + 13 * t * t);
            int v = y + s * lround(.68 * j);
            for (int u = trail; u <= lead; u++)
                far_pixel(x + d * u, v,
                          j > 8 && j < 22 && u > 12 - j / 3 && u < 21 - j / 2 ? .95
                          : u > lead - 2                                      ? .8
                                                                              : .5);
        }
        for (int j = 0; j < 10; j++)
            far_pixel(x + d * (30 + j), y + s * (6 - j / 4), .5);
    }
    for (int j = 0; j < 56; j++)
        far_pixel(x - d * (24 + j), y + lround(j * .06 * sin(beat - j * .06)), .5);
}

static void far_shoal(int x, int y, int d, double p) {
    for (int i = 0; i < 90; i++) {
        double a = i * 2.39996, r = sqrt((i + .5) / 90);
        int u = x + lround(120 * r * cos(a) + 7 * sin(3 * p + i));
        int v = y + lround(30 * r * sin(a) * (1 + .3 * sin(5 * p)) + 4 * sin(7 * p + r * 5 + i % 3));
        double shade = i % 5 ? .5 : 1.5;
        for (int j = 0; j < 5; j++)
            far_pixel(u + d * j, v, shade);
        far_pixel(u + d * 2, v - 1, shade);
        far_pixel(u - d, v - 1, shade);
        far_pixel(u - d, v + 1, shade);
    }
}

static void draw_giant(double p) {
    if (giant.timer)
        return;
    int x = lround(giant.x), y = lround(giant.y + 5 * sin(2 * p));
    if (giant.kind == WHALE)
        distant_whale(x, y, giant.dir, p);
    else if (giant.kind == MANTA)
        manta(x, y, giant.dir, p);
    else
        far_shoal(x, y, giant.dir, p);
}

static void eels(double p) {
    if (scene.eels <= 0 || W < 620)
        return;
    int orange = vary(40, 2);
    for (int i = 0; i < 9; i++) {
        int x = site_x(scene.eels) + (i * 5 % 9 - 4) * 8 + (int)vary(41 + i, 5);
        int y = floor_y(235) + i * 2 / 3;
        // Colony members rise and settle at their own pace.
        double rise = .72 + .28 * sin(2 * p + i * 1.9);
        int h = lround((24 + (int)vary(60 + i, 18)) * rise * eels_out);
        oval(x, y + 1, 5, 2, INK);
        oval(x, y + 1, 4, 1, 0x8d86a0);
        if (h < 3)
            continue;
        int d = flow < 0 ? 1 : -1; // Face the current that carries their food.
        for (int layer = 0; layer < 2; layer++) {
            int u = x;
            for (int j = 0; j < h; j++) {
                double t = (double)j / h;
                u = x + lround(t * (4 * flow * t + 3 * sin(3 * p + 4 * t + i)));
                if (!layer) {
                    box(u - 2, y - j, 5, 1, INK);
                    continue;
                }
                box(u - 1, y - j, 3, 1, orange && j % 8 < 4 ? 0xf08a3c : 0xf3e9cf);
                if (!orange && (j * 5 + i) % 7 < 2)
                    dot(u + j % 3 - 1, y - j, 0x564a63);
                dot(u + 1, y - j, orange && j % 8 < 4 ? 0xb85a2c : 0xb9a99a);
            }
            oval(u + d * 2, y - h, 4 - layer, 3 - layer, layer ? orange ? 0xf08a3c : 0xf3e9cf : INK);
            if (layer)
                dot(u + d * 3, y - h - 1, INK);
        }
    }
}

// Faint sparks brighten and fade in place instead of streaming past.
static void plankton(double p) {
    static const Color hues[] = {0x143c3c, 0x34205a, 0x18442a, 0x1a3264, 0x4a3418};
    int count = lround(16. * W * H / (REF_W * REF_H));
    for (int i = 0; i < count; i++) {
        double pulse = sin((2 + i % 3) * p + i * 2.4);
        if (pulse <= 0)
            continue;
        int x = vary(1000 + i, W) + lround(9 * sin(p + i)), y = vary(2000 + i, water_h());
        Color hue = hues[scene.mood];
        double a = pulse * pulse;
        glow(x, y, 6,
             ((Color)((hue >> 16) * a) << 16) | ((Color)((hue >> 8 & 255) * a) << 8) |
                 (Color)((hue & 255) * a));
        glow(x, y, 2, (Color)(60 * a) * 0x010101);
    }
}

#ifdef LIVE
static void tick_quiet(int threat, int first) {
    double goal = threat ? 0 : 1;
    // Duck quickly, then take a while to trust the water again.
    eels_out += (goal < eels_out ? .07 : .008) * (goal - eels_out);
    if (first) {
        giant.timer = 30 * (12 + pick(35));
    } else if (giant.timer && !threat) {
        if (--giant.timer == 0) {
            giant.kind = pick(3);
            giant.dir = pick(2) ? 1 : -1;
            giant.x = giant.dir > 0 ? -GIANT_REACH : W + GIANT_REACH;
            giant.y = water_y(92 + pick(42));
        }
    } else if (!giant.timer) {
        double step = .42 * fmax(1, W / 752.);
        if (threat && giant.kind == SHOAL)
            step = (W + 2. * GIANT_REACH) / 85;
        giant.x += giant.dir * step;
        if (giant.x < -GIANT_REACH - 1 || giant.x > W + GIANT_REACH + 1)
            giant.timer = 30 * (45 + pick(90));
    }
    // The whale's bulk softens the shafts of light until it has passed.
    overcast = giant.timer || giant.kind != WHALE
                   ? 0
                   : .7 * ease((fmin(giant.x, W - giant.x) + GIANT_REACH) / (GIANT_REACH + 60.));
}
#endif
