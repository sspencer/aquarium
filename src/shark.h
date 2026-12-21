// Shared silhouette shark renderer for deep background water and foreground passes.
typedef struct {
    int x, y, d;
} Shark;

static void shark_pixel(Shark s, int u, int v, Color c, int front) {
    int x = s.x + s.d * u, y = s.y + v;
    if ((unsigned)x < (unsigned)W && (unsigned)y < (unsigned)H &&
        (front || *mask_px(opening, x, y)))
        dot(x, y, c);
}

static void draw_shark_styled(Shark s, double p, int front) {
    if (!s.d)
        return;
    const Color dark = front ? 0x18314f : 0x071831;
    const Color back = front ? 0x2a5075 : 0x0c2240;
    const Color rim = front ? 0x6ba4c7 : 0x25506a;
    const Color belly = front ? 0x9ec0d4 : 0x1c3e56;
    const Color gill = front ? 0x0f2036 : 0x20405b;
    const Color mouth = front ? 0x0a1324 : 0x040e23;
    const Color teeth = front ? 0xf2f8ff : 0x7495a2;
    const Color eye_out = front ? 0xd40c1c : 0xff7133;
    const Color eye_in = front ? 0xff3b3b : 0xffdc78;

    // Longitudinal stations from the caudal peduncle to the snout.
    static const int section[][3] = {{-73, -4, 3},  {-56, -6, 5},  {-35, -12, 9}, {-10, -18, 15},
                                     {12, -20, 19}, {34, -18, 18}, {52, -13, 14}, {67, -7, 10},
                                     {78, -3, 3},   {81, 0, 1}};
    double beat = (front ? 34 : 13) * p + .4 * sin((front ? 9 : 4) * p);
    int sway = lround((front ? 7 : 5) * sin(beat));
    for (int v = -38; v <= 26; v++) {
        double t = v < 0 ? -v / 38. : v / 26.;
        int lead = lround(-67 - t * t * (v < 0 ? 34 : 24) + t * 5 * cos(beat));
        int width = lround((1 - t) * (14 + 11 * t));
        if (front) {
            shark_pixel(s, lead + 1, v + sway, INK, 1);
            shark_pixel(s, lead - width - 1, v + sway, INK, 1);
        }
        for (int j = 0; j <= width; j++)
            shark_pixel(s, lead - j, v + sway, j ? dark : back, front);
    }
    for (int j = 0; j < 32; j++) {
        int left = -21 - j / 4, right = 16 - j * 4 / 3;
        if (front) {
            shark_pixel(s, left - 1, -14 - j, INK, 1);
            shark_pixel(s, right + 1, -14 - j, INK, 1);
        }
        for (int u = left; u <= right; u++)
            shark_pixel(s, u, -14 - j, u == right ? rim : back, front);
    }
    for (int k = 1; k < 10; k++) {
        const int *a = section[k - 1], *b = section[k];
        for (int u = a[0]; u <= b[0]; u++) {
            double t = (u - a[0]) / (double)(b[0] - a[0]);
            int top = lround(a[1] + t * (b[1] - a[1]));
            int bottom = lround(a[2] + t * (b[2] - a[2]));
            int offset = u < 0 ? lround(sway * u * u / 5329.) : 0;
            if (front) {
                shark_pixel(s, u, top - 1 + offset, INK, 1);
                shark_pixel(s, u, bottom + 1 + offset, INK, 1);
            }
            for (int v = top; v <= bottom; v++) {
                Color c = v == top ? rim : v < top + 5 ? back : dark;
                if (v > bottom * .54 && u > -47)
                    c = belly;
                shark_pixel(s, u, v + offset, c, front);
            }
        }
    }
    for (int j = 0; j < 27; j++) {
        if (front) {
            shark_pixel(s, 3 - j - 1, 9 + j, INK, 1);
            shark_pixel(s, 3 - j + (26 - j), 9 + j, INK, 1);
        }
        for (int u = 0; u < 26 - j; u++)
            shark_pixel(s, 3 - j + u, 9 + j, dark, front);
    }
    for (int k = 0; k < 3; k++)
        for (int j = -6; j < 8; j++)
            shark_pixel(s, 32 + 4 * k + j * j / 19, j, gill, front);
    for (int j = 0; j < 26; j++) {
        int y = 3 + j / 5;
        for (int v = 0; v <= j * (26 - j) / 34; v++)
            shark_pixel(s, 49 + j, y + v, v == 0 && j % 4 < 2 ? teeth : mouth, front);
    }
    // A narrow amber eye in deep water; fierce glowing red eye in scary foreground mode.
    if (front) {
        glow(s.x + s.d * 54, s.y - 4, 11, 0x8a0810);
        // Furrowed angry brow above the eye.
        for (int j = 0; j < 8; j++)
            shark_pixel(s, 50 + j, -6 + j / 3, INK, 1);
    }
    for (int j = 0; j < 7; j++) {
        shark_pixel(s, 51 + j, -5 + j / 3, eye_out, front);
        if (j > 1 && j < 6)
            shark_pixel(s, 51 + j, -4 + j / 3, eye_in, front);
    }
    if (front) {
        shark_pixel(s, 54, -4, 0xffb3a8, 1);
        shark_pixel(s, 55, -4, 0xff2028, 1);
    }
}

static void draw_shark(Shark s, double p) {
    draw_shark_styled(s, p, 0);
}
