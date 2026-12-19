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
static void kelp(int x, int y, int h, double p, int red) {
    for (int k = -2; k <= 2; k++) {
        int length = h - abs(k) * h / 5;
        for (int j = 0; j < length; j++) {
            double t = (double)j / length;
            int u = x + (.21 * k + sin(6 * t + p + k) * .13) * j;
            int r = 1 + (int)(sin(t * tau / 2) * 3);
            box(u - r - 1, y - j, 2 * r + 3, 1, INK);
            box(u - r, y - j, 2 * r, 1, red ? 0xaa2355 : 0x00605e);
            box(u - r, y - j, r, 1, red ? 0xff5362 : 0x08b790);
            if (t > .65)
                dot(u - r, y - j, red ? 0xffab64 : 0x70f3a6);
        }
    }
}
// Moving shafts of light, sampled along a slanted water column.
static void sunlight(double p) {
    int rays[W + H];
    for (int i = 0; i < W + H; i++) {
        double u = i + .8 * sin(i * .07 + 3 * p);
        double wave = .5 + .29 * sin(.081 * u + 2 * p) + .21 * sin(.173 * u - 3 * p);
        rays[i] = lround(31 * wave * wave * wave);
    }
    for (int j = 0; j < 225; j++) {
        int shift = j / 3 + lround(3 * sin(j * .032 + 4 * p));
        for (int i = 30; i < W - 30; i++) {
            unsigned char *v = screen[j][i];
            int a = rays[i + shift] * (245 - j) / 245;
            v[0] = fmin(255, v[0] + a / 5);
            v[1] = fmin(255, v[1] + a * 3 / 4);
            v[2] = fmin(255, v[2] + a);
        }
    }
}
static void anemone(int x, int y, double p) {
    for (int i = -6; i <= 6; i++) {
        int h = 14 + round(4 * sin(i * 3.7 + 5 * p));
        int u = x;
        for (int j = 0; j < h; j++) {
            u = x + i + j * i / 8 + lround(3 * sin(j * .22 + 4 * p + i * .45));
            box(u - 1, y - j, 3, 1, 0x12717d);
            dot(u, y - j, 0x30dbbd);
        }
        oval(u, y - h, 2, 2, 0x5affc8);
        dot(u, y - h - 1, 0xeeffbd);
    }
    oval(x, y, 14, 4, INK);
    oval(x, y - 1, 11, 2, 0x267284);
}
