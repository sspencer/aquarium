static int xedge_l(int ref_x) {
    return W < 360 ? (int)lround((double)ref_x * W / REF_W) : ref_x;
}
static int xedge_r(int ref_x) {
    return W < 360 ? (int)lround((double)ref_x * W / REF_W) : W - (REF_W - ref_x);
}
static int pier_x(int side) {
    int inset = 18 + vary(4400 + side, W < 360 ? 14 : 32);
    return side ? W - inset : inset;
}
// Peppermint one run, spearmint the next.
static void pier(int x, int y, int r, int base, double haze) {
    Color candy = scene.flip ? 0x16a567 : 0xf03656, shine = scene.flip ? 0x7be8a4 : 0xff8996;
    y += (int)vary(30 + x * 8 / W, 51) - 20;
    for (int j = y; j < base; j++)
        for (int i = -r; i <= r; i++) {
            double u = i / (double)r;
            int stripe = (j + lround(r * asin(u)) + 200) % 26;
            Color c = stripe < 12 ? candy : 0xd5f7ff;

            if (i == 2 - r)
                c = stripe < 12 ? shine : 0xffffff;
            dot(x + i, j, abs(i) == r ? 0x321d46 : c);
            if ((unsigned)(x + i) < (unsigned)W && (unsigned)j < (unsigned)H)
                submerged(px(screen, x + i, j), .42 * pow((u + .25) / 1.25, 2));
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
            if ((unsigned)i < (unsigned)W && (unsigned)j < (unsigned)H &&
                memcmp(px(screen, i, j), px(deep, i, j), 3))
                submerged(px(screen, i, j), haze);
}
static void sand_shadow(int x, int y, int w, int h, double strength) {
    for (int j = -h; j <= h; j++)
        for (int i = -w; i <= w; i++) {
            double a = 1. - (double)i * i / (w * w) - (double)j * j / (h * h);
            if (a > 0 && (unsigned)(x + i) < (unsigned)W && (unsigned)(y + j) < (unsigned)H)
                submerged(px(screen, x + i, y + j), a * a * strength);
        }
}
static void scenery(void) {
    ensure_canvas();
    double sy_light = (double)REF_H / H;
    double sx_light = (double)REF_W / W;
    double center_light = site_x(.25 + .01 * vary(4300, 51));
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            double light = exp(-y * .013 * sy_light) * (.72 + .28 * cos((x - center_light) * .013 * sx_light));
            int r = 2 + 16 * light, g = 17 + 167 * light, b = 43 + 146 * light;
            dot(x, y, (r << 16) | (g << 8) | b);
        }
    // A distant forest of tiered firs on rolling ridges, seen through the weeds.
    for (int layer = 0; layer < 2; layer++) {
        Color pine = layer ? 0x08344a : 0x0a435a;
        double phase = pick(63) * .1;
        for (int x = 0; x < W; x += 16 + pick(32)) {
            int y = lround(water_y(158 + 25 * layer + 20 * sin(x * .022 + phase)));
            int h = lround(water_y(32 + pick(56)));
            box(x - 24, y, 48, floor_y(220) - y, pine);
            for (int j = 0; j < h; j++) {
                int r = (j + 2 * (j % (h / 4 + 1))) / 6;
                box(x - r, y - h + j, 2 * r + 1, 1, pine);
                if (r > 3 && !pick(10))
                    dot(x + pick(2 * r) - r, y - h + j, 0x639c96);
            }
        }
    }
    // Two layers of long ribbon weeds receding into the water.
    int weeds = (int)lround((48.0 + vary(4301, 62)) * W / REF_W);
    int quarter = W > 4 ? W / 4 : 1;
    int weed_base = floor_y(220);
    for (int layer = 0; layer < 2; layer++)
        for (int i = 0; i < weeds; i++) {
            int x = pick(W), h = 23 + pick(43) + abs(x - W / 2) * pick(86) / quarter;
            for (int j = 0; j < h; j++) {
                double t = (double)j / h;
                int u = x + sin(t * 6 + i) * 12 * t + 16 * t * cos(i);
                int w = 1 + 4 * sin(3.14 * t);
                box(u - w, weed_base - j, 2 * w, 1, layer ? 0x043347 : 0x06283d);
                box(u - w, weed_base - j, 2, 1, layer ? 0x095061 : 0x073246);
            }
        }
    int rocks = (int)lround(78.0 * W / REF_W);
    for (int j = 0; j < rocks; j++) {
        int x = pick(W), y = floor_y(202) + pick(19), r = 5 + pick(20);
        oval(x, y, r, r * 2 / 3, 0x052f44);
        oval(x, y - 3, r - 2, r / 2, 0x0b4053);
        box(x - r / 2, y - 3 - r / 2, r, 1, 0x1b6669);
    }
    memcpy(deep, screen, frame_bytes());

    int sand_top = floor_y(218);
    for (int x = 0; x < W; x++) {
        int y = sand_top + 3 * sin(x * .07) + 4 * cos(x * .032);
        for (int j = y; j < H; j++) {
            int a = (int)(16 * sin(x * .024) + 10 * sin(.5 * j + sin(x * .055) * 2)) + pick(12);
            int l = (j - y) * 2 + a;
            dot(x, j, ((90 + l) << 16) | ((135 + l / 2) << 8) | (128 - l / 9));
        }
    }
    int specks = (int)lround(1250.0 * W / REF_W);
    for (int i = 0; i < specks; i++) {
        int x = pick(W), y = floor_y(225) + pick(45), r = pick(3);
        box(x, y, r + 1, 1, i % 3 ? 0x61887e : 0xeee4a8);
    }
    int pebbles = (int)lround(50.0 * W / REF_W);
    for (int j = 0; j < pebbles; j++) {
        int x = pick(W), y = floor_y(230) + pick(40);
        oval(x, y, 3, 2, 0x345361);
        oval(x, y - 1, 2, 1, 0x729993);
    }
    int haze_top = floor_y(210), haze_ref = floor_y(258);
    for (int y = haze_top; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (!memcmp(px(screen, x, y), px(deep, x, y), 3))
                continue;
            double distance = fmax(0., (haze_ref - y) / 48.);
            double edge = (x - W / 2.) / (W / 2.);
            submerged(px(screen, x, y), .68 * distance * distance + .22 * edge * edge);
        }
    int bp_l = xedge_l(90 + vary(4420, 50)), bp_r = xedge_r(390 - vary(4421, 50));
    sand_shadow(bp_l - 3, floor_y(224), 25, 6, .77);
    sand_shadow(bp_r + 3, floor_y(224), 25, 6, .77);
    sand_shadow(xedge_l(72), floor_y(243), 88, 18, .75);
    sand_shadow(xedge_r(420), floor_y(243), 83, 18, .75);
    sand_shadow(W / 2 + 17, floor_y(242), 27, 7, .84);
    for (int i = 0; i < 2; i++)
        if (W >= 620 && scene.relic[i] > 0)
            sand_shadow(site_x(scene.relic[i]), floor_y(228), 52, 9, .8);
    relics(floor_y(229));
    pier(bp_l, (int)lround(water_y(110)), 6, floor_y(225), .38);
    pier(bp_r, (int)lround(water_y(95)), 6, floor_y(225), .38);
    memcpy(backdrop, screen, frame_bytes());
    pier(pier_x(0), (int)lround(water_y(61)), 9, floor_y(243), .04);
    pier(pier_x(1), (int)lround(water_y(64)), 9, floor_y(243), .04);
    mark_piers();
    finish_scene();
}
static void ripples(double p) {
    int count = (int)lround(130.0 * W / REF_W);
    for (int i = 0; i < count; i++) {
        int u = (i * 103) % W + 7 * sin(4 * p + i), v = 3 + (i * 17) % 27 + 2 * cos(5 * p + i);
        int w = 3 + (i % 13) + 3 * sin(i + 6 * p);
        box(u, v, w, 1, i % 3 ? 0x3dc9cd : 0x92efe5);
    }
}

// Subpixel drift increases toward the tips. Interpolate adjacent samples
// from the distant layer only, keeping the pillars and substrate fixed.
static void current(double p) {
    int top = (int)lround(water_y(34)), bot = floor_y(203);
    if (bot <= top)
        bot = top + 1;
    double span = (double)(bot - top);
    for (int y = top; y < bot; y++) {
        double t = (bot - y) / span;
        double dx = 5 * t * sin(2 * p + y * .033) + 2 * t * sin(3 * p - y * .065);
        int step = (int)floor(dx);
        double f = dx - step;
        for (int x = 8; x < W - 8; x++)
            if (*mask_px(opening, x, y)) {
                unsigned char *a = px(deep, x + step, y), *b = px(deep, x + step + 1, y);
                unsigned char *dst = px(screen, x, y);
                for (int k = 0; k < 3; k++)
                    dst[k] = a[k] * (1 - f) + b[k] * f;
            }
    }
    // Moving caustics on the shallow sand.
    int caustics_top = floor_y(224);
    for (int x = 0; x < W; x++) {
        double wave = 2 * sin(3 * p + x * .063) + sin(x * .14 - 4 * p);
        for (int y = caustics_top; y < H; y++) {
            double v = sin(y * .52 + wave) + cos(x * .085 - y * .17 + 2 * p);
            if (v > 1.65) {
                int a = (v - 1.65) * 60;
                unsigned char *rgb = px(screen, x, y);
                for (int k = 0; k < 3; k++)
                    rgb[k] = fmin(255, rgb[k] + a);
            }
        }
    }
}
