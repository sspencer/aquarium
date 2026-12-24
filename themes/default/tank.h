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
static int pier_x(int side) {
    int inset = (int)lround((50 + vary(4400 + side, 39)) * fmin(1, W / 420.));
    return side ? W - inset : inset;
}
static int left_lantern_x(void) {
    return pier_x(0) + lround((32 + vary(4410, 30)) * fmin(1, W / 420.));
}
static int right_lantern_x(void) {
    return pier_x(1) - lround((32 + vary(4411, 30)) * fmin(1, W / 420.));
}
static int chest_x(void) {
    return W < 620 ? site_x(scene.flip ? .34 : .66) : site_x(scene.chest);
}
// Lanterns hang on chains of different lengths from run to run.
static int hang(int k) {
    return (int)vary(30 + k, 61) - 25;
}
static int middle_lantern(void) {
    return W >= 450 && vary(33, 3);
}
// Height of an arch opening above its springline, for the style of this run.
static double arch_rise(int j, int r) {
    double t = (double)abs(j) / r;
    if (scene.arches == 1)
        return r * sqrt(fmax(0, 4 - (1 + t) * (1 + t))); // Pointed.
    if (scene.arches == 2)
        return .7 * r * sqrt(1 - pow(t, 6)); // Shouldered.
    return sqrt(r * r - j * j);
}
static void pillar(int x) {
    int base = floor_y(230);
    int cap = (int)lround(water_y(51));
    int plinth = floor_y(209);
    for (int y = -5; y < base; y += 15)
        stone(x - 13, y, 26, 15, 1);
    for (int j = 0; j < 3; j++) {
        stone(x - 20 + j * 2, cap + j * 8, 40 - j * 4, 8, 1);
        stone(x - 16 - j * 3, plinth + j * 9, 32 + j * 6, 9, 1);
    }
    for (int i = 0; i < 9; i++) {
        int u = x - 17 + pick(33);
        box(u, cap, 2, 2 + pick(11), 0x125056);
        box(u, cap, 2, 2, 0x299981);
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
    ensure_canvas();
    double scale_y = H * 310. / REF_H;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int u = x + y / 3;
            int ray = (u % 83 < 12) + (u % 91 < 34) + (u % 83 < 3);
            int a = (int)((1. - y / scale_y) * (11 + ray * 2));
            if (a < 0)
                a = 0;
            dot(x, y, 0x09233f + a * 0x000705);
        }
    // Broken terraces and pairs of lintelled columns in the distance.
    int skyline = floor_y(229);
    for (int layer = 0; layer < 2; layer++) {
        Color rock = layer ? 0x103454 : 0x154660;
        int spacing = 36 + pick(46);
        for (int x = -pick(spacing); x < W; x += spacing) {
            int y = skyline - lround(water_y(14 + pick(layer ? 46 : 73)));
            box(x, y, spacing, skyline - y, rock);
            for (int j = 0; j < 3; j++)
                box(x + j * 4, y - 3 * j, spacing - j * 8, 4, rock);
            if (pick(3))
                continue;
            int h = 19 + pick(33);
            for (int j = 0; j < 2; j++) {
                int u = x + 9 + j * (spacing - 24);
                box(u, y - h, 6, h, rock);
                box(u - 2, y - h, 10, 4, rock);
            }
            if (pick(2))
                box(x + 4, y - h - 5, spacing - 8, 5, rock);
        }
    }
    memcpy(deep, screen, frame_bytes());
    int arch_y = (int)lround(water_y(88 + vary(4300, 52)));
    if (arch_y < 60)
        arch_y = 60;
    int col_top = arch_y - 8;
    int col_h = floor_y(230) - col_top;
    int gap = scene.gap, r = gap / 2;
    int arches_half = (W / 2 + 120) / gap;
    for (int i = -arches_half; i <= arches_half; i++) {
        int x = W / 2 + scene.shift + i * gap;
        // The last style is a ruin where the crowns of some vaults have crumbled away.
        int broken = scene.arches == 3 && vary(700 + i, 3) == 0;
        for (int j = -r; j <= r; j++) {
            int h = arch_y - arch_rise(j, r);
            if (broken) {
                int block = (j + r) / 6;
                double t = fabs(block * 6. / r - 1);
                h = lround(h * (.5 + .5 * t * t * t)) - vary(720 + i * 40 + block, 11);
            }
            box(x + j, 0, 1, h, 0x112a46);
            box(x + j, h, 1, 4, 0x19516a);
        }
        if (col_h > 0)
            box(x + r - 10, col_top, 21, col_h, 0x112a46);
        box(x + r - 14, col_top - 4, 29, 10, 0x193e56);
    }
    int ruins = (int)lround(135.0 * W / REF_W);
    int floor_top = floor_y(229);
    for (int i = 0; i < ruins; i++) {
        int x = pick(W), h = 5 + pick(41);
        box(x, floor_top - h, 5 + pick(17), h, 0x102841);
    }
    int ll = left_lantern_x(), rl = right_lantern_x();
    int lh = (int)lround(water_y(65)), rh = (int)lround(water_y(83));
    int side_ch = (int)lround(water_y(163));
    for (int i = 0; i < 2; i++) {
        chain(i ? rl : ll, (i ? rh : lh) + hang(i));
        chain(i ? W - 32 : 30, side_ch);
    }
    if (middle_lantern())
        chain(W / 2, (int)lround(water_y(72)) + hang(2));
    int wall_end = floor_y(242);
    int flare_bot = floor_y(178);
    for (int y = -8; y < wall_end; y += 14) {
        int n = 1 + pick(2) + (y < 40) + (y > flare_bot);
        if (W < 360 && n > 2)
            n = 2;
        for (int i = 0; i < n; i++) {
            stone(i * 23 - 7, y, 23, 14, 0);
            stone(W - 17 - i * 23, y, 23, 14, 0);
        }
    }
    memcpy(backdrop, screen, frame_bytes());
    pillar(pier_x(0));
    pillar(pier_x(1));
    mark_piers();
    for (int j = 0; j < 4; j++)
        for (int x = -15; x < W; x += 27)
            stone(x + 13 * (j % 2), floor_top + j * 12, 27, 12, j == 0);
    int pebbles = (int)lround(130.0 * W / REF_W);
    for (int i = 0; i < pebbles; i++) {
        int x = pick(W), y = floor_y(228) + pick(8);
        oval(x, y, 2 + pick(6), 1 + pick(4), INK);
        box(x - 1, y - 2, 3, 1, 0x615777);
    }
    relics(floor_y(231));
    chest(chest_x(), floor_y(218));
    finish_scene();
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
