static void kelp(int x, int y, int h, double p, int red) {
    for (int k = -2; k <= 2; k++) {
        int length = h - abs(k) * h / 5;
        for (int j = 0; j < length; j++) {
            double t = (double)j / length;
            int u = x + (.095 * flow * t + .21 * k + sin(6 * t + p + k) * .13) * j;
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
static double overcast;
static void sunlight(double p) {
    int span = W + H;
    for (int i = 0; i < span; i++) {
        double u = i + .8 * sin(i * .07 + 3 * p);
        double wave = .5 + .29 * sin(.081 * u + 2 * p) + .21 * sin(.173 * u - 3 * p);
        ray_buf[i] = lround(31 * wave * wave * wave * (1 - overcast));
    }
    int wh = water_h(), fade = wh + 20;
    int margin = (W == REF_W && H == REF_H) ? 30 : 0;
    for (int j = 0; j < wh; j++) {
        int shift = j / 3 + lround(3 * sin(j * .032 + 4 * p));
        for (int i = margin; i < W - margin; i++) {
            int idx = i + shift;
            if (idx < 0)
                idx = 0;
            else if (idx >= span)
                idx = span - 1;
            unsigned char *v = px(screen, i, j);
            int a = ray_buf[idx] * (fade - j) / fade;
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
