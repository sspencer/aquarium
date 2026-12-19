static unsigned char front_pier[H][W];
static void overlay_piers(void) {
    for (int j = 36; j < 243; j++)
        for (int side = 0; side < 2; side++) {
            int x = side ? 456 : 24;
            for (int i = x - 15; i <= x + 15; i++)
                if (front_pier[j][i])
                    memcpy(screen[j][i], backdrop[j][i], 3);
        }
}
static void pier(int x, int y, int r, int base, double haze) {
    for (int j = y; j < base; j++)
        for (int i = -r; i <= r; i++) {
            double u = i / (double)r;
            int stripe = (j + lround(r * asin(u)) + 200) % 26;
            Color c = stripe < 12 ? 0xf03656 : 0xd5f7ff;

            if (i == 2 - r)
                c = stripe < 12 ? 0xff8996 : 0xffffff;
            dot(x + i, j, abs(i) == r ? 0x321d46 : c);
            submerged(screen[j][x + i], .42 * pow((u + .25) / 1.25, 2));
        }
    for (int j = 0; j < 2; j++) {
        int v = j ? base - 10 : y;
        box(x - r - 4, v, 2 * r + 9, 10, 0x42204d);
        box(x - r - 3, v + 1, 2 * r + 7, 7, 0xc57524);
        box(x - r - 3, v + 2, 2 * r + 7, 3, 0xffdf6a);
        box(x - r, v + 2, 3, 3, 0xfffee5);
    }
    oval(x, y - 10, r + 2, r + 2, 0x49214d);
    oval(x, y - 10, r, r, 0xe32758);
    oval(x - 3, y - 13, r / 2, r / 2, 0xff8987);
    oval(x - 4, y - 14, 2, 2, 0xffffdb);
    oval(x, y, r + 5, 3, 0xe6ffff);
    box(x - 2, y - r - 15, 5, 5, 0xffcb51);
    for (int j = y - r - 16; j < base; j++)
        for (int i = x - r - 6; i <= x + r + 6; i++)
            if (memcmp(screen[j][i], deep[j][i], 3))
                submerged(screen[j][i], haze);
}
static void sand_shadow(int x, int y, int w, int h, double strength) {
    for (int j = -h; j <= h; j++)
        for (int i = -w; i <= w; i++) {
            double a = 1. - (double)i * i / (w * w) - (double)j * j / (h * h);
            if (a > 0 && (unsigned)(x + i) < W && (unsigned)(y + j) < H)
                submerged(screen[y + j][x + i], a * a * strength);
        }
}
static void scenery(void) {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            double light = exp(-y * .013) * (.72 + .28 * cos((x - 215) * .013));
            int r = 2 + 16 * light, g = 17 + 167 * light, b = 43 + 146 * light;
            dot(x, y, (r << 16) | (g << 8) | b);
        }
    // Two layers of long ribbon weeds receding into the water.
    for (int layer = 0; layer < 2; layer++)
        for (int i = 0; i < 80; i++) {
            int x = pick(W), h = 23 + pick(43) + abs(x - 240) * pick(86) / 120;
            for (int j = 0; j < h; j++) {
                double t = (double)j / h;
                int u = x + sin(t * 6 + i) * 12 * t + 16 * t * cos(i);
                int w = 1 + 4 * sin(3.14 * t);
                box(u - w, 220 - j, 2 * w, 1, layer ? 0x043347 : 0x06283d);
                box(u - w, 220 - j, 2, 1, layer ? 0x095061 : 0x073246);
            }
        }
    for (int j = 0; j < 78; j++) {
        int x = pick(W), y = 202 + pick(19), r = 5 + pick(20);
        oval(x, y, r, r * 2 / 3, 0x052f44);
        oval(x, y - 3, r - 2, r / 2, 0x0b4053);
        box(x - r / 2, y - 3 - r / 2, r, 1, 0x1b6669);
    }
    memcpy(deep, screen, sizeof deep);

    for (int x = 0; x < W; x++) {
        int y = 218 + 3 * sin(x * .07) + 4 * cos(x * .032);
        for (int j = y; j < H; j++) {
            int a = (int)(16 * sin(x * .024) + 10 * sin(.5 * j + sin(x * .055) * 2)) + pick(12);
            int l = (j - y) * 2 + a;
            dot(x, j, ((90 + l) << 16) | ((135 + l / 2) << 8) | (128 - l / 9));
        }
    }
    for (int i = 0; i < 1250; i++) {
        int x = pick(W), y = 225 + pick(45), r = pick(3);
        box(x, y, r + 1, 1, i % 3 ? 0x61887e : 0xeee4a8);
    }
    for (int j = 0; j < 50; j++) {
        int x = pick(W), y = 230 + pick(40);
        oval(x, y, 3, 2, 0x345361);
        oval(x, y - 1, 2, 1, 0x729993);
    }
    for (int y = 210; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (!memcmp(screen[y][x], deep[y][x], 3))
                continue;
            double distance = fmax(0., (258 - y) / 48.);
            double edge = (x - 240.) / 240.;
            submerged(screen[y][x], .68 * distance * distance + .22 * edge * edge);
        }
    sand_shadow(107, 224, 25, 6, .77);
    sand_shadow(379, 224, 25, 6, .77);
    sand_shadow(72, 243, 88, 18, .75);
    sand_shadow(420, 243, 83, 18, .75);
    sand_shadow(257, 242, 27, 7, .84);
    pier(110, 110, 6, 225, .38);
    pier(376, 95, 6, 225, .38);
    memcpy(backdrop, screen, sizeof screen);
    pier(24, 61, 9, 243, .04);
    pier(456, 64, 9, 243, .04);
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            front_pier[j][i] = memcmp(backdrop[j][i], screen[j][i], 3) != 0;
    memcpy(backdrop, screen, sizeof screen);
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            opening[j][i] = memcmp(deep[j][i], screen[j][i], 3) == 0;
}
static void ripples(double p) {
    for (int i = 0; i < 130; i++) {
        int u = (i * 103) % W + 7 * sin(4 * p + i), v = 3 + (i * 17) % 27 + 2 * cos(5 * p + i);
        int w = 3 + (i % 13) + 3 * sin(i + 6 * p);
        box(u, v, w, 1, i % 3 ? 0x3dc9cd : 0x92efe5);
    }
}

// Subpixel drift increases toward the tips. Interpolate adjacent samples
// from the distant layer only, keeping the pillars and substrate fixed.
static void current(double p) {
    for (int y = 34; y < 203; y++) {
        double t = (203 - y) / 169.;
        double dx = 5 * t * sin(2 * p + y * .033) + 2 * t * sin(3 * p - y * .065);
        int step = (int)floor(dx);
        double f = dx - step;
        for (int x = 8; x < W - 8; x++)
            if (opening[y][x]) {
                unsigned char *a = deep[y][x + step], *b = deep[y][x + step + 1];
                for (int k = 0; k < 3; k++)
                    screen[y][x][k] = a[k] * (1 - f) + b[k] * f;
            }
    }
    // Moving caustics on the shallow sand.
    for (int x = 0; x < W; x++) {
        double wave = 2 * sin(3 * p + x * .063) + sin(x * .14 - 4 * p);
        for (int y = 224; y < H; y++) {
            double v = sin(y * .52 + wave) + cos(x * .085 - y * .17 + 2 * p);
            if (v > 1.65) {
                int a = (v - 1.65) * 60;
                unsigned char *rgb = screen[y][x];
                for (int k = 0; k < 3; k++)
                    rgb[k] = fmin(255, rgb[k] + a);
            }
        }
    }
}
