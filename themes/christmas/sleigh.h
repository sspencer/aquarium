// A pair of curved reins connects each pair of fish to the sleigh.
static void rein(int x, int y, int end, int v) {
    for (int i = x; i <= end; i++) {
        double t = (i - x) / (double)(end - x);
        dot(i, lround(y + (v - y) * t + 8 * t * (1 - t)), 0xffce69);
    }
}
static void tow_fish(int x, int y, int k, double beat) {
    Color scales = k % 2 ? 0x1addbc : 0xff8849;
    for (int j = -5; j <= 5; j++) {
        int u = x - 10 - abs(j) / 2;
        box(u, y + j + lround(sin(beat)), 3 + 5 - abs(j), 1, 0x0a2541);
        if (abs(j) < 5)
            box(u + 1, y + j + lround(sin(beat)), 5 - abs(j), 1, 0xffb642);
    }
    oval(x, y, 9, 5, 0x092341);
    oval(x, y, 8, 4, scales);
    oval(x + 1, y + 2, 5, 1, 0xffedbd);
    box(x - 3, y - 4, 2, 9, 0xbb193e);
    box(x - 2, y - 4, 1, 9, 0xffda45);
    box(x + 4, y - 2, 2, 3, INK);
    dot(x + 4, y - 2, 0xfff9df);
    box(x - 2, y - 5, 4, 1, 0xffe78a);
}
enum { DROP_FRAME = 445 * CALM, LAND_FRAME = 550 * CALM };
static void delivery(int x, int y, double p, int loaded) {
    int lead = x + 176, level = y + lround(3 * sin(5 * p - 2));
    for (int s = -1; s <= 1; s += 2) {
        int u = x + 23, v = y - 1;
        for (int k = 0; k < 4; k++) {
            int a = x + 51 + k * 28 + (s > 0 ? 7 : 0);
            int b = y + s * (10 + 2 * sin(k + 6 * p)) + 4 * sin(5 * p - .5 * k);
            rein(u, v, a - 2, b);
            u = a - 2;
            v = b;
        }
        rein(u, v, lead - 2, level);
        for (int k = 0; k < 4; k++) {
            int a = x + 51 + k * 28 + (s > 0 ? 7 : 0);
            int b = y + s * (10 + 2 * sin(k + 6 * p)) + 4 * sin(5 * p - .5 * k);
            tow_fish(a, b, k + (s > 0), 28 * p + k + s);
        }
    }
    tow_fish(lead, level, 0, 28 * p + 4);
    // Keep the nose red between pulses. The halo shares the pier mask.
    double pulse = .5 + .5 * cos(30 * p);
    int nose = lead + 10;
    glow(nose, level, 8 + lround(6 * pulse), (Color)(30 + 170 * pulse) << 16);
    oval(nose, level, 4, 4, 0x7b0520);
    oval(nose, level, 3, 3, 0xb00719 + ((Color)(79 * pulse) << 16) + ((Color)(27 * pulse) << 8));
    if (pulse > .45)
        box(nose, level - 2, 2, 2, 0xffc7a6);
    // Parcels, sweeping red body, gold trim and curled runners.
    gift(x - 14, y, 13, 0x1ea46c, 0xffef97);
    if (loaded)
        gift(x - 2, y, 19, 0xf3274d, 0xffcd32);
    gift(x + 10, y, 12, 0x159597, 0xfff3c8);
    for (int i = -25; i <= 25; i++) {
        int top = y - 2 -
                  (i < -10  ? (i + 10) * (i + 10) / 18
                   : i > 15 ? (i - 15) * (i - 15) / 15
                            : 0);
        int bottom = y + 11 - i * i / 52;
        box(x + i, top, 1, bottom - top + 2, 0x4b1739);
        box(x + i, top, 1, bottom - top, 0xc62347);
        box(x + i, top, 1, 2, 0xffde66);
        dot(x + i, bottom - 1, 0xff594e);
    }
    for (int s = -1; s <= 1; s += 2)
        box(x + s * 13, y + 9, 3, 7, 0xe9a136);
    box(x - 23, y + 15, 49, 2, 0xffcb49);
    for (int i = 0; i < 19; i++) {
        double a = i * .25;
        box(x + 25 + round(4 * sin(a)), y + 11 + round(4 * cos(a)), 2, 2, 0xffdf78);
    }
    box(x - 4, y + 4, 9, 1, 0xffef99);
    box(x, y, 1, 9, 0xffef99);
    oval(x, y + 4, 2, 2, 0xffcf32);
}
static void santa_shark(int x, int y, double p) {
    if (x < -100 || x > W + 115)
        return;
    draw_shark((Shark){x, y, 1}, p);
    // Perched on the shark's forehead behind the eye, masked behind the pillars.
    int hx = x + 44, hy = y - 14;
    unsigned char before[32][40][3];
    int left = hx - 20 < 0 ? 0 : hx - 20, right = hx + 20 > W ? W : hx + 20;
    int top = hy - 22 < 0 ? 0 : hy - 22, bot = hy + 10 > H ? H : hy + 10;
    if (left >= right || top >= bot)
        return;
    for (int j = top; j < bot; j++)
        memcpy(before[j - (hy - 22)], px(screen, left, j), 3 * (right - left));
    santa(hx, hy, 1, 11, p);
    for (int j = top; j < bot; j++)
        for (int i = left; i < right; i++) {
            unsigned char *pixel = px(screen, i, j), *old = before[j - (hy - 22)][i - left];
            if (!*mask_px(opening, i, j))
                memcpy(pixel, old, 3);
            else if (memcmp(pixel, old, 3))
                submerged(pixel, .26);
        }
}
static int sleigh_x(int n) {
    double speed = 1.26 * (W + 370) / 850.0 / CALM;
    return -185 + (int)lround((n - 155 * CALM) * speed);
}
static Shark patrol(int n) {
    double p = tau * n / FRAMES;
    int shark_x = sleigh_x(n) - 135;
    int shark_y =
        (int)lround(water_y(122)) + (int)lround(9 * sin(3 * p - .65) + 2 * sin(9 * p - .65));
    return (Shark){shark_x, shark_y, 1};
}
static void sleigh_pass(int n, double p) {
    Shark s = patrol(n);
    santa_shark(s.x, s.y, p);
    int x = sleigh_x(n);
    if (x < -201 || x > W + 32)
        return;
    int y = (int)lround(water_y(113)) + (int)lround(9 * sin(3 * p) + 2 * sin(9 * p));
    unsigned char before[52][233][3];
    int left = x - 32 < 0 ? 0 : x - 32, right = x + 201 > W ? W : x + 201;
    int top = y - 28 < 0 ? 0 : y - 28, bot = y + 24 > H ? H : y + 24;
    if (left >= right || top >= bot)
        return;
    for (int j = top; j < bot; j++)
        memcpy(before[j - (y - 28)], px(screen, left, j), 3 * (right - left));
    delivery(x, y, p, n < DROP_FRAME);
    for (int j = top; j < bot; j++)
        for (int i = left; i < right; i++) {
            unsigned char *pixel = px(screen, i, j), *old = before[j - (y - 28)][i - left];
            if (!*mask_px(opening, i, j))
                memcpy(pixel, old, 3);
            else if (memcmp(pixel, old, 3)) {
                // Far row sits slightly behind the lower row. Preserve the red light.
                double haze = (i > x + 32 && j < y) ? .36 : .29;
                // The harnessed team follows a shallow arc behind the pillars.
                haze += .085 * cos(2 * p + .014 * (i - x));
                if (i >= x + 181 && pixel[0] > pixel[1] * 2)
                    haze = .09;
                submerged(pixel, haze);
            }
        }
}
