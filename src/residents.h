static void draw_hat(int x, int y, int d, int r, double p);
// Two shell swaps per loop return both shells to their starting places.
static void shell(int x, int y, int blue) {
    Color rim = blue ? 0x84fff3 : 0xffdd89, mid = blue ? 0x298eb3 : 0xe56847;
    oval(x, y, 7, 6, INK);
    oval(x, y, 6, 5, mid);
    oval(x, y - 1, 4, 4, rim);
    oval(x, y, 3, 3, INK);
    oval(x, y, 2, 2, mid);
    box(x, y, 3, 1, rim);
    box(x - 4, y - 3, 2, 1, 0xffffff);
}

static void hermit(double p) {
    int back = p >= tau / 2;
    double t = 2 * p / tau - back;
    int d = back ? -1 : 1, y = H - 14;
    int center = W / 2 - 17 * back, reach = fmin(52, W / 4);
    double walk = ease(t / .36), leave = ease((t - .64) / .36);
    int old = center - d * (17 + lround((reach - 17 + 17 * back) * (1 - walk)));
    int next = center + d * lround((reach - 17 * back) * leave);
    double swap = ease((t - .46) / .12);
    int x = lround(old * (1 - swap) + next * swap);
    int peek = lround(3 * sin(tau * ease((t - .36) / .1)));
    int step = lround(sin(34 * p) * (walk < 1 || leave > 0));
    oval(x, y + 5, 10, 2, 0x482740);
    oval(x, y, 7, 4, INK);
    oval(x, y, 6, 3, 0xff7841);
    for (int i = -2; i <= 2; i++) {
        int u = x + 3 * i + (i % 2 ? step : -step);
        box(u - 1, y + 1, 3, 5, INK);
        box(u, y + 1, 1, 4, 0xff6546);
    }
    shell(old, y - lround(6 * (1 - swap)), back);
    shell(next, y - lround(6 * swap), !back);
    for (int i = 0; i < 2; i++) {
        int u = x + d * (5 + 4 * i + peek);
        box(u - 1, y - 5, 3, 7, 0xf54939);
        oval(u, y - 6, 2, 2, INK);
        oval(u, y - 6, 1, 1, 0xfff4bc);
        dot(u + d, y - 6, INK);
    }
    oval(x + d * 10, y + 1, 3, 3, INK);
    oval(x + d * 10, y + 1, 2, 2, 0xff8953);
    dot(x + d * 11, y, INK);
    draw_hat(x + d * (7 + peek), y - 8, d, 3, p);
}

// Courting seahorses. Their tails are braided together, so wherever one goes the
// other follows. They dance above their fronds, and when the waltz comes up they
// cross the tank, touch noses, and lead a chain of babies home.
static void seahorse_body(int x, int y, int d, int pink, double size, double c) {
    Color body = pink ? 0xff7086 : 0xffab31, light = pink ? 0xffc1b3 : 0xffeb87;
    Color shade = pink ? 0xc93f66 : 0xd97a18;
#define SZ(v) lround((v) * size)
    oval(x - d * SZ(3), y - SZ(10), SZ(3) + lround(sin(c * .5)), SZ(4), 0xffdaa4);
    oval(x + d * SZ(2), y - SZ(9), SZ(5) + 1, SZ(8) + 1, INK);
    oval(x + d * SZ(2), y - SZ(9), SZ(5), SZ(8), shade);
    oval(x + d * SZ(3), y - SZ(9), SZ(4), SZ(7), body);
    oval(x + d * SZ(4), y - SZ(8), SZ(2), SZ(5), light);
    if (size > .7)
        for (int j = 0; j < 4; j++)
            box(x + d * 1 - 2, y - 14 + 3 * j, 4, 1, shade);
    oval(x + d * SZ(2), y - SZ(19), SZ(6), SZ(5), INK);
    oval(x + d * SZ(2), y - SZ(19), SZ(5), SZ(4), body);
    for (int i = -1; i <= 1; i++)
        box(x - d + i * SZ(3), y - SZ(25) + abs(i), fmax(1, SZ(2)), SZ(4), light);
    oval(x + d * SZ(9), y - SZ(17), SZ(5), SZ(2), INK);
    oval(x + d * SZ(9), y - SZ(17), SZ(4), SZ(1), body);
    if (size > .7) {
        oval(x + d * 4, y - 20, 2, 2, INK);
        dot(x + d * 5, y - 21, 0xffffff);
        box(x + d * 2 - 1, y - 17, 2, 1, pink ? 0xff3f6a : 0xff8b52);
        draw_hat(x, y - 24, d, 4, c * .1);
    } else
        box(x + d * SZ(4), y - SZ(20), 1, 2, INK);
#undef SZ
}
static void seahorse_tail(double x, double y, double tx, double ty, int pink) {
    Color body = pink ? 0xff7086 : 0xffab31, light = pink ? 0xffc1b3 : 0xffeb87;
    for (int layer = 1; layer >= 0; layer--)
        for (int j = 0; j <= 20; j++) {
            double t = j / 20.;
            int r = lround(4 - 2 * t) + layer;
            int u = lround(mixd(x, tx, t * t)), v = lround(mixd(y, ty, sin(t * 1.5708)));
            oval(u, v, r, r, layer ? INK : body);
            if (!layer && j % 4 == 0)
                box(u - 1, v, 2, 1, light);
        }
}

typedef struct {
    double x, y, spin, close, babies;
} Couple;
static double pair_home_x(void) {
    return W * 3 / 4;
}
enum { WALTZ = 880 };
// clock drives the everyday dance; t is the frame of the waltz, or -1 at rest.
static Couple couple_at(double clock, double t, unsigned salt) {
    double hx = pair_home_x(), hy = floor_y(239) - fmin(60, H / 4) - 9;
    double lap = clock / FRAMES - floor(clock / FRAMES);
    double rise = .5 - .5 * cos(tau * ramp(lap, .1, .9));
    Couple c = {hx + 24 * sin(2 * tau * lap) * rise, hy - fmin(46, H / 6) * rise + 3 * sin(12 * tau * lap),
                2 * tau * ramp(lap, .12, .88), ramp(lap, .44, .47) - ramp(lap, .54, .57), 0};
    if (t < 0)
        return c;
    // Each waltz picks a fresh place for the kiss.
    double kx = W * (.34 + .24 * noise(salt, 71)), ky = water_y(82 + 34 * noise(salt, 72));
    double tour = ramp(t, 0, 80) - ramp(t, WALTZ - 70, WALTZ);
    double out = ramp(t, 90, 380), back = ramp(t, 510, 800), away = out - back;
    double arc = sin(3.1416 * (out < 1 ? out : back));
    double x = mixd(hx, kx, away) + 6 * sin(t * tau / 150) * away;
    double y = mixd(hy, ky, away) - 22 * arc + 5 * sin(t * tau / 75) * away;
    c.x = mixd(c.x, x, tour);
    c.y = mixd(c.y, y, tour);
    c.spin = c.spin * (1 - tour) + 3 * tau * out + 2 * tau * back;
    c.close = c.close * (1 - tour) + ramp(t, 380, 405) - ramp(t, 490, 515);
    c.babies = ramp(t, 440, 465) * (1 - ramp(t, 820, 850));
    return c;
}
static void seahorse_pair(double clock, double t, unsigned salt) {
    Couple c = couple_at(clock, t, salt);
    int cx = lround(c.x), cy = lround(c.y);
    // Babies trail along the couple's own path, each holding the next one's tail.
    for (int k = 4; k >= 0 && c.babies > 0; k--) {
        double then = fmax(440, t - 15 - 11 * k), before = fmax(440, then - 11);
        Couple a = couple_at(clock - t + then, then, salt), b = couple_at(clock - t + before, before, salt);
        double fan = 1 - ramp(t, 510, 580);
        int u = lround(a.x + fan * 32 * cos(k * 1.26 + clock * .03) * c.babies);
        int v = lround(a.y + fan * 19 * sin(k * 1.26 + clock * .03) * c.babies + 3 * sin(clock * .12 + k));
        int d = a.x < b.x - .2 ? -1 : 1;
        for (int layer = 1; layer >= 0; layer--)
            for (int j = 0; j < 8; j++)
                oval(u - d * (j > 4 ? j - 4 : 0), v + j - 1, layer, layer, layer ? INK : k % 2 ? 0xff7086 : 0xffab31);
        seahorse_body(u, v + 2, d, k % 2, .5 * c.babies, clock + k * 5);
    }
    double reach = 19 - 4.5 * c.close, across = cos(c.spin);
    int front = sin(c.spin) > 0;
    // The braid: two strands trade places in front as they wind down.
    for (int i = 0; i < 2; i++) {
        int who = i ? front : !front, s = who ? 1 : -1;
        int x = cx + lround(s * reach * across), y = cy + lround(s * 3 * sin(c.spin));
        int d = x < cx || (x == cx && s < 0) ? 1 : -1;
        seahorse_tail(x, y - 3, cx + s * 3 * across, cy + 13, who);
        seahorse_body(x, y, d, who, 1, clock);
    }
    for (int layer = 1; layer >= 0; layer--)
        for (int j = 0; j < 19; j++)
            for (int i = 0; i < 2; i++) {
                double a = j * .52 + clock * .02;
                int s = (i == 0) == (sin(a) > 0) ? 1 : -1;
                int u = cx + lround(s * 3.4 * cos(a) * (1 - j / 26.)), v = cy + 12 + j;
                int r = (j < 12 ? 2 : 1) + layer;
                oval(u, v, r, r, layer ? INK : s > 0 ? 0xff7086 : 0xffab31);
            }
    int pulse = c.close > .5 ? 1 + ((long)clock / 8 & 1) : 0;
    if (pulse)
        heart(cx, cy - 36, pulse == 2 ? 2.2 : 1.8);
    // Little hearts drift up behind the dance.
    for (int k = 0; k < (t < 0 ? 2 : 4); k++) {
        double age = fmod(clock + k * (t < 0 ? 75 : 37), 150) / 60;
        if (age < 1)
            heart(cx + lround(14 * sin(k * 2.4 + age * 3)), cy - 28 - lround(26 * age), .9 - .3 * age);
    }
}
static void seahorse_home(void) {
    int cx = pair_home_x(), base = floor_y(239), h = fmin(60, H / 4), sway = lround(4 * flow);
    for (int s = -1; s <= 1; s += 2)
        for (int j = 0; j <= h; j++) {
            int u = cx + s * lround(8 * sin(3.1416 * j / h)) + lround((double)j / h * sway);
            box(u - 1, base - j, 3, 1, 0x09403d);
            dot(u, base - j, 0x88db67);
            if (j % 13 == 5) {
                int side = j % 2 ? 1 : -1;
                oval(u + side * 4, base - j, 5, 3, 0x137e62);
                oval(u + side * 4, base - j - 1, 4, 1, 0x88db67);
            }
        }
}
