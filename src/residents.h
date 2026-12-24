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

static double ease(double t) {
    t = fmin(1, fmax(0, t));
    return t * t * (3 - 2 * t);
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
}

static void seahorse(int x, int y, int d, int pink, double p) {
    Color body = pink ? 0xff7086 : 0xffab31, light = pink ? 0xffc1b3 : 0xffeb87;
    // Curl the tail around the tip of the stem.
    for (int layer = 2; layer; layer--)
        for (int i = 0; i <= 34; i++) {
            double a = i * .18, r = 4.5 - .11 * i;
            oval(x + d * lround(r * cos(a)), y + lround(r * sin(a)), layer, layer,
                 layer == 2 ? INK : body);
        }
    oval(x - d, y - 10, 3 + lround(sin(42 * p)), 4, 0xffdaa4);
    oval(x + d * 4, y - 9, 5, 8, INK);
    oval(x + d * 4, y - 9, 4, 7, body);
    oval(x + d * 6, y - 8, 2, 5, light);
    for (int j = 0; j < 3; j++)
        box(x + d * 2 - 1, y - 12 + 3 * j, 3, 1, light);
    oval(x + d * 3, y - 18, 6, 5, INK);
    oval(x + d * 3, y - 18, 5, 4, body);
    for (int i = -1; i <= 1; i++)
        box(x + i * 3, y - 24 + abs(i), 2, 4, light);
    oval(x + d * 10, y - 16, 5, 2, INK);
    oval(x + d * 10, y - 16, 4, 1, body);
    oval(x + d * 5, y - 19, 2, 2, INK);
    dot(x + d * 6, y - 20, 0xffffff);
}

static void seahorses(double p, double out) {
    double turn = ease((p / tau - .24) / .55);
    double lift = .5 - .5 * cos(tau * turn);
    int cx = W * 3 / 4, base = floor_y(239), h = fmin(60, H / 4);
    int sway = lround(7 * flow);
    for (int s = -1; s <= 1; s += 2)
        for (int j = 0; j <= h; j++) {
            int u = cx + s * 16 + lround((double)j / h * sway);
            box(u - 1, base - j, 3, 1, 0x09403d);
            dot(u, base - j, 0x88db67);
            if (j % 13 == 5) {
                int side = j % 2 ? 1 : -1;
                oval(u + side * 4, base - j, 5, 3, 0x137e62);
                oval(u + side * 4, base - j - 1, 4, 1, 0x88db67);
            }
        }
    double a = 2 * tau * turn;
    for (int i = 0; i < 2; i++) {
        int s = (i == 0) == (sin(a) > 0) ? -1 : 1;
        int x = cx + sway + s * lround(16 * cos(a));
        int y = base - h - lround(lift * fmin(82, H / 3) + s * 14 * sin(a));
        y += lround((H + 30 - y) * (1 - out));
        seahorse(x, y, cos(a) < 0 ? s : -s, s > 0, p + s);
    }
}
