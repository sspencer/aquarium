static void stone(int x, int y, int w, int h, int lit) {
    Color base = lit ? 0x444066 : 0x24213f, edge = lit ? 0x77789a : 0x41405e;
    box(x, y, w, h, INK);
    box(x + 1, y + 1, w - 2, h - 2, lit ? 0x292341 : 0x17162f);
    box(x + 1, y + 1, w - 3, h - 4, base);
    box(x + 2, y + 1, w - 4, 1, edge);
    box(x + 1, y + 2, 1, h - 6, edge);
    for (int i = 0; i < 4; i++)
        box(x + 2 + pick(w - 6), y + 2 + pick(h - 5), 2, 1, 0x302944);
    if (!pick(3)) {
        int u = x + w / 2;
        for (int j = 1; j < h / 2; j++)
            dot(u + j / 2, y + j, INK);
    }
}
static void pillar(int x) {
    for (int y = -5; y < 230; y += 15)
        stone(x - 13, y, 26, 15, 1);
    for (int j = 0; j < 3; j++) {
        stone(x - 20 + j * 2, 51 + j * 8, 40 - j * 4, 8, 1);
        stone(x - 16 - j * 3, 209 + j * 9, 32 + j * 6, 9, 1);
    }
    for (int i = 0; i < 9; i++) {
        int u = x - 17 + pick(33);
        box(u, 51, 2, 2 + pick(11), 0x125056);
        box(u, 51, 2, 2, 0x299981);
    }
}
static void chain(int x, int y) {
    for (int j = -3; j < y; j += 7) {
        box(x - 2, j, 5, 6, INK);
        box(x - 1, j + 1, 1, 4, 0x696087);
        box(x, j + 4, 1, 4, INK);
    }
}
static void lantern(int x, int y, double p) {
    glow(x, y, 36 + 2 * sin(p), 0x82301a);
    box(x - 6, y - 9, 13, 18, INK);
    box(x - 4, y - 6, 9, 12, 0xfb5a26);
    box(x - 3, y - 4, 7, 8, 0xffb62e);
    box(x - 1, y - 2, 3, 5, 0xfff6a5);
    for (int i = -1; i <= 1; i += 2) {
        box(x - 7, y + i * 7 - 1, 15, 3, INK);
        box(x - 5, y + i * 7 - 1, 11, 1, 0xc47850);
    }
    box(x - 2, y - 12, 5, 3, INK);
}
static void chest(int x, int y) {
    box(x - 19, y - 9, 39, 23, INK);
    box(x - 16, y - 12, 33, 5, INK);
    box(x - 17, y - 7, 35, 19, 0x80313a);
    box(x - 15, y - 10, 31, 6, 0xde5e32);
    for (int i = -1; i <= 1; i += 2) {
        box(x + i * 13 - 2, y - 10, 5, 22, 0x522337);
        box(x + i * 13 - 1, y - 9, 3, 21, 0xffae30);
        box(x + i * 13 - 1, y - 8, 3, 3, 0xffef88);
    }
    box(x - 17, y - 2, 35, 4, INK);
    box(x - 17, y - 2, 35, 1, 0xffbf32);
    box(x - 5, y - 4, 11, 10, INK);
    box(x - 4, y - 3, 9, 8, 0xffac23);
    box(x - 1, y - 1, 3, 4, INK);
    for (int i = 0; i < 27; i++) {
        int u = x - 33 + pick(62), v = y + 10 + pick(7);
        box(u, v, 5, 3, INK);
        box(u, v, 5, 2, 0xff9823);
        box(u + 1, v, 3, 1, 0xffea63);
    }
}
static void scenery(void) {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int u = x + y / 3;
            int ray = (u % 83 < 12) + (u % 91 < 34) + (u % 83 < 3);
            int a = (int)((1. - y / 310.) * (11 + ray * 2));
            dot(x, y, 0x09233f + a * 0x000705);
        }
    memcpy(deep, screen, sizeof deep);
    for (int i = 0; i < 5; i++) {
        int x = i * 115 + 10;
        for (int j = -57; j <= 57; j++) {
            int h = 113 - sqrt(57 * 57 - j * j);
            box(x + j, 0, 1, h, 0x112a46);
            box(x + j, h, 1, 4, 0x19516a);
        }
        box(x + 47, 105, 21, 125, 0x112a46);
        box(x + 43, 101, 29, 10, 0x193e56);
    }
    for (int i = 0; i < 135; i++) {
        int x = pick(W), h = 5 + pick(41);
        box(x, 229 - h, 5 + pick(17), h, 0x102841);
    }
    for (int i = 0; i < 2; i++) {
        int x = i ? 413 : 66;
        pillar(x);
        chain(i ? 372 : 107, i ? 83 : 65);
        chain(i ? 448 : 30, 163);
    }
    for (int y = -8; y < 242; y += 14) {
        int n = 1 + pick(2) + (y < 40) + (y > 178);
        for (int i = 0; i < n; i++) {
            stone(i * 23 - 7, y, 23, 14, 0);
            stone(W - 17 - i * 23, y, 23, 14, 0);
        }
    }
    for (int j = 0; j < 4; j++)
        for (int x = -15; x < W; x += 27)
            stone(x + 13 * (j % 2), 229 + j * 12, 27, 12, j == 0);
    for (int i = 0; i < 130; i++) {
        int x = pick(W), y = 228 + pick(8);
        oval(x, y, 2 + pick(6), 1 + pick(4), INK);
        box(x - 1, y - 2, 3, 1, 0x615777);
    }
    chest(327, 218);
    memcpy(backdrop, screen, sizeof screen);
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            opening[j][i] = memcmp(deep[j][i], screen[j][i], 3) == 0;
}
static void coral(int x, int y, int height, double p, int purple) {
    Color shade = purple ? 0x643097 : 0xc13a57;
    Color lit = purple ? 0xc466ff : 0xff7544;
    Color tip = purple ? 0xffbbff : 0xffdc75;
    // Fan branches share a trunk and flex progressively toward the tips.
    for (int layer = 0; layer < 2; layer++)
        for (int b = -3; b <= 3; b++) {
            int h = height - abs(b) * height / 7 + (b % 2) * 3 + round(4 * sin(b * 9.1 + x));
            for (int j = 0; j < h; j++) {
                double t = (double)j / h;
                int u = x + lround(b * 7.6 * (1 - cos(t * 3.14)) * .5 + sin(10 * t + b) * 1.4 +
                                   t * t * 3 * sin(4 * p + b * .4));
                int v = y - j;
                int r = 1 + (int)(2.8 * (1 - t));
                box(u - r - 1, v, 2 * r + 3, 1, layer ? shade : INK);
                if (layer)
                    box(u - r, v, r + 1, 1, lit);
                if (j == h - 1) {
                    oval(u, v, layer ? 2 : 3, layer ? 2 : 3, layer ? lit : INK);
                    if (layer)
                        box(u - 1, v - 2, 2, 2, tip);
                }
                if (j == h * 2 / 3) {
                    int dir = b < 0 ? -1 : 1;
                    for (int k = 0; k < 9; k++) {
                        int z = u + dir * (k < 5 ? k : 5);
                        box(z - 2, v - k, 5, 1, layer ? lit : INK);
                        if (layer && k == 8)
                            box(z - 1, v - k, 2, 2, tip);
                    }
                }
            }
        }
}
