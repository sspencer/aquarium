static int xedge_l(int ref_x) {
    return W < 360 ? (int)lround((double)ref_x * W / REF_W) : ref_x;
}
static int xedge_r(int ref_x) {
    return W < 360 ? (int)lround((double)ref_x * W / REF_W) : W - (REF_W - ref_x);
}
static void overlay_piers(void) {
    int y0 = (int)lround(water_y(36));
    if (y0 < 0)
        y0 = 0;
    int y1 = floor_y(243);
    if (y1 > H)
        y1 = H;
    for (int j = y0; j < y1; j++)
        for (int side = 0; side < 2; side++) {
            int x = side ? W - 24 : 24;
            for (int i = x - 15; i <= x + 15; i++)
                if ((unsigned)i < (unsigned)W && *mask_px(front_mask, i, j))
                    memcpy(px(screen, i, j), px(backdrop, i, j), 3);
        }
}
// Peppermint one run, spearmint the next.
static void pier(int x, int y, int r, int base, double haze) {
    Color candy = scene.flip ? 0x16a567 : 0xf03656, shine = scene.flip ? 0x7be8a4 : 0xff8996;
    y += scene.on ? (int)vary(30 + x * 8 / W, 51) - 20 : 0;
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
// Lit windows and tiny bulbs, collected while painting so they can twinkle.
static struct {
    int x, y;
    Color c;
} glints[420];
static int glint_count;
static void glint(int x, int y, Color c) {
    if (glint_count < 420 && (unsigned)x < (unsigned)W && (unsigned)y < (unsigned)H) {
        glints[glint_count].x = x;
        glints[glint_count].y = y;
        glints[glint_count++].c = c;
    }
}
static Color far_off(Color c, double haze) {
    return mix(c, 0x1f6796, haze);
}
static double hill_y(double x, int near) {
    double u = x * REF_W / W;
    return near ? floor_y(203) + 7 * sin(u * .021 + 1) + 4 * sin(u * .053)
                : floor_y(176) + 13 * sin(u * .015 + 2.4) + 6 * sin(u * .041 + 1);
}
static void snowy_pine(int x, int y, int h, double haze) {
    static const Color bulbs[] = {0xff4a5e, 0xffd84a, 0x5af0a0, 0x6ad0ff};
    int tier = h / 4 > 4 ? h / 4 : 4;
    box(x - 1, y - 3, 3, 4, far_off(0x5a3a34, haze));
    for (int j = 0; j < h; j++) {
        int w = j * 2 / 5 + (j % tier >= 2), v = y - 3 - h + j;
        box(x - w, v, 2 * w + 1, 1, far_off(j % 2 ? 0x0f5a4a : 0x0b4a42, haze));
        box(x - w, v, w / 2 + 1, 1, far_off(j % tier == 0 || j < 3 ? 0xf4fbff : 0x9fd0e0, haze));
        if (j % 5 == 4)
            glint(x - w + 1 + pick(2 * w), v, bulbs[pick(4)]);
    }
    glint(x, y - 4 - h, 0xffe88a);
}
// Gingerbread walls, icing roofs, somebody home.
static void cottage(int x, int y, int w, int h, int kind) {
    static const Color walls[] = {0xa8653f, 0x8f4f45, 0xb87a4a, 0x7a4a5a};
    double haze = .26;
    Color wall = far_off(walls[kind % 4], haze), edge = far_off(0x4a2a38, haze), snow = far_off(0xf6fbff, .08);
    box(x - w / 2 - 1, y - h, w + 2, h + 1, edge);
    box(x - w / 2, y - h, w, h, wall);
    box(x - w / 2, y - h, 2, h, far_off(0xe0a070, haze));
    if (kind == 3) {
        // A little church steeple.
        box(x - 6, y - h - 22, 13, 24, edge);
        box(x - 5, y - h - 21, 11, 23, wall);
        for (int j = 0; j < 20; j++)
            box(x - j * 7 / 20, y - h - 41 + j, j * 14 / 20 + 1, 1, snow);
        box(x, y - h - 47, 1, 7, far_off(0xffd84a, .1));
        box(x - 2, y - h - 45, 5, 1, far_off(0xffd84a, .1));
        glint(x - 1, y - h - 14, 0xffd070);
        glint(x + 1, y - h - 12, 0xffd070);
    }
    int roof = w / 2 + 5;
    for (int j = 0; j < roof * 3 / 4; j++) {
        int half = roof - j * 4 / 3;
        box(x - half, y - h - j, 2 * half + 1, 1, j < 2 ? far_off(0xc8e4f4, .1) : snow);
    }
    for (int i = -roof; i <= roof; i += 3)
        box(x + i, y - h, 2, 1 + (i * i) % 4, snow);
    if (kind != 3) {
        box(x + w / 4, y - h - roof * 3 / 4 - 3, 5, 9, edge);
        box(x + w / 4 - 1, y - h - roof * 3 / 4 - 5, 7, 3, snow);
    }
    box(x - 3, y - 10, 7, 11, edge);
    box(x - 2, y - 9, 5, 10, far_off(kind % 2 ? 0x2c8a5a : 0xc8324a, haze));
    for (int s = -1; s <= 1; s += 2) {
        int u = x + s * (w / 4 + 2);
        box(u - 3, y - h + 3, 7, 7, edge);
        for (int j = 0; j < 5; j++)
            for (int i = 0; i < 5; i++)
                if (i != 2 && j != 2)
                    glint(u - 2 + i, y - h + 4 + j, 0xffc860);
    }
    // Gumdrops along the eaves.
    static const Color gum[] = {0xff5a70, 0x62e08a, 0xffd84a, 0xc07af0};
    for (int i = -w / 2 + 2; i < w / 2; i += 5)
        box(x + i, y - h + 1, 2, 2, far_off(gum[(i + 40) % 4], .1));
}
static void scenery(void) {
    ensure_canvas();
    glint_count = 0;
    static const double at[] = {0, .16, .45, .75, 1.01};
    static const Color water[] = {0x49b4cc, 0x2684b0, 0x1a5590, 0x173c78, 0x1b2f66};
    gradient(at, water, 26);
    // The moon, wobbling in through a clear patch of ice.
    int mx = W * 63 / 100, my = lround(water_y(52)), mr = 17;
    glow(mx, my, 62, 0x2c5a66);
    oval(mx, my, mr, mr, 0xbfe6ee);
    oval(mx - 1, my - 1, mr - 2, mr - 2, 0xe6fbf6);
    oval(mx - 6, my - 4, 3, 2, 0xc2e4e6);
    oval(mx + 5, my + 5, 4, 3, 0xc2e4e6);
    oval(mx + 4, my - 8, 2, 1, 0xc2e4e6);
    // Peaks, then two rounds of snowy hills with a village tucked between.
    int peaks = 3 + W / 110;
    for (int k = 0; k < peaks; k++) {
        int x = W * (2 * k + 1) / (2 * peaks) + pick(40) - 20, h = 38 + pick(46), base = floor_y(182);
        for (int j = 0; j < h; j++) {
            int w = j * 5 / 6 + pick(2);
            box(x - w, base - h + j, w + 1, 1, j < h / 3 + (int)noise(k, j) * 3 ? 0x9fd2e4 : 0x2d72a2);
            box(x + 1, base - h + j, w, 1, j < h / 4 ? 0x6fb0d0 : 0x225f90);
        }
    }
    for (int x = 0; x < W; x++) {
        int y = hill_y(x, 0);
        for (int j = y; j < floor_y(225); j++)
            dot(x, j, j < y + 2 ? 0x9cd0e4 : mix(0x5c9cc2, 0x2f6b9c, fmin(1, (j - y) / 34.)));
    }
    for (int i = 0; i < W / 13; i++) {
        int x = pick(W);
        snowy_pine(x, hill_y(x, 0) + 2, 11 + pick(12), .38);
    }
    int homes = 3 + W / 105;
    for (int k = 0; k < homes; k++) {
        int x = W * (2 * k + 1) / (2 * homes) + pick(17) - 8, w = 24 + pick(9);
        cottage(x, hill_y(x, 1) + 6, w, 15 + pick(6), k == homes / 2 ? 3 : pick(3));
    }
    for (int x = 0; x < W; x++) {
        int y = hill_y(x, 1) + 4;
        for (int j = y; j < H; j++)
            dot(x, j, j < y + 2 ? 0xd2ecf6 : mix(0x86b8d6, 0x4c84b0, fmin(1, (j - y) / 26.)));
    }
    // The near hill hides the lights behind it.
    int kept = 0;
    for (int i = 0; i < glint_count; i++)
        if (glints[i].y < hill_y(glints[i].x, 1) + 4)
            glints[kept++] = glints[i];
    glint_count = kept;
    for (int i = 0; i < W / 22; i++) {
        int x = pick(W);
        snowy_pine(x, hill_y(x, 1) + 8, 18 + pick(16), .16);
    }
    memcpy(deep, screen, frame_bytes());

    // Deep fresh snow, drifting toward the glass.
    int snow_top = floor_y(222);
    for (int x = 0; x < W; x++) {
        int y = snow_top + 3 * sin(x * .05) + 3 * cos(x * .021);
        for (int j = y; j < H; j++) {
            double t = fmin(1, (double)(j - y) / 40);
            double drift = sin(x * .031 + 5 * sin(j * .11)) + .6 * sin(j * .42 + sin(x * .043) * 2.4);
            Color c = mix(0x8fbcdc, 0xe9f5ff, t * .75 + .13 * drift + .12);
            if (drift < -1.05)
                c = mix(c, 0x6f9fca, .35);
            dot(x, j, j == y ? 0xf4fbff : c);
        }
    }
    for (int i = 0; i < W * 2 / 3; i++) {
        int x = pick(W), y = floor_y(227) + pick(43);
        dot(x, y, i % 3 ? 0xffffff : 0x9cc4e2);
    }
    for (int i = 0; i < W / 26; i++) {
        int x = pick(W), y = floor_y(236) + pick(32), r = 3 + pick(5);
        oval(x, y + 1, r + 1, 2, 0x86b2d6);
        oval(x, y, r, 2, 0xf8fcff);
    }
    // The frozen surface, fringed with icicles.
    for (int x = 0; x < W; x++) {
        int y = 5 + 1.6 * sin(x * .06) + noise(x / 3, 4) * 2;
        for (int j = 0; j < y; j++)
            dot(x, j, j < 2 ? 0xffffff : j > y - 2 ? 0x8fd0e6 : 0xd6f0fa);
    }
    for (int x = 3; x < W; x += 5 + pick(9)) {
        int h = 5 + pick(17), w = 1 + pick(2);
        for (int j = 0; j < h; j++) {
            int q = lround(w * (1 - (double)j / h));
            box(x - q, 5 + j, 2 * q + 1, 1, 0x9fdcee);
            dot(x - q, 5 + j, 0xf4fdff);
        }
    }
    int bp_l = xedge_l(110), bp_r = xedge_r(376);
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
    pier(24, (int)lround(water_y(61)), 9, floor_y(243), .04);
    pier(W - 24, (int)lround(water_y(64)), 9, floor_y(243), .04);
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            *mask_px(front_mask, i, j) = memcmp(px(backdrop, i, j), px(screen, i, j), 3) != 0;
    memcpy(backdrop, screen, frame_bytes());
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            *mask_px(opening, i, j) = memcmp(px(deep, i, j), px(screen, i, j), 3) == 0;
    tint_scene();
}
// Northern lights, refracted down through the ice.
static void aurora(double p) {
    int top = lround(water_y(24)), reach = lround(water_y(96));
    for (int x = 0; x < W; x++) {
        double u = x * 6.3 / W;
        double a = .5 + .5 * sin(u * 1.7 + 2 * p + 1.3 * sin(u * .9 - p)), b = .5 + .5 * sin(u * 2.6 - 3 * p + 2);
        double fold = .72 + .28 * sin(x * .31 + 5 * sin(u * 3 + p));
        int y0 = top + lround(18 * sin(u * 1.3 + p) + 7 * sin(u * 4 - 2 * p)) + 12;
        for (int j = 0; j < reach; j++) {
            int y = y0 + j;
            if ((unsigned)y >= (unsigned)H || !*mask_px(opening, x, y))
                continue;
            double t = (double)j / reach, v = fmin(1, j / 7.) * pow(1 - t, 1.7) * fold;
            add_light(x, y, 0x18a86a, a * v * .78);
            add_light(x, y, 0x7a2c9a, b * v * t * 1.9);
        }
    }
}
static void twinkle(long clock) {
    for (int i = 0; i < glint_count; i++) {
        if (!*mask_px(opening, glints[i].x, glints[i].y))
            continue;
        int warm = glints[i].c == 0xffc860 || glints[i].c == 0xffd070;
        if (warm ? hash(glints[i].x / 9, clock / 240 + glints[i].y / 9) % 9 : (clock / 11 + i) % 3)
            dot(glints[i].x, glints[i].y, glints[i].c);
        else if (warm)
            dot(glints[i].x, glints[i].y, 0x3a4a6a);
    }
}
static void snowfall(long clock, double p) {
    int wh = water_h() + 26, flakes = W * wh / 700;
    for (int i = 0; i < flakes; i++) {
        int size = i % 9 == 0 ? 2 : i % 3 == 0;
        int fall = size == 2 ? 3 : size ? 2 : 1;
        // Whole passes per loop keep the exported reel seamless.
        double y = fmod(noise(i, 91) + (double)fall * clock / FRAMES, 1) * wh;
        int x = (int)(noise(i, 92) * W + drift_x * .6 + 9 * sin(4 * p + i) + W) % W, v = lround(y);
        if (size == 2) {
            box(x - 2, v, 5, 1, 0xe6f8ff);
            box(x, v - 2, 1, 5, 0xe6f8ff);
            dot(x - 1, v - 1, 0xb8e2f4), dot(x + 1, v - 1, 0xb8e2f4);
            dot(x - 1, v + 1, 0xb8e2f4), dot(x + 1, v + 1, 0xb8e2f4);
        } else if (size)
            box(x, v, 2, 2, 0xd8f2ff);
        else
            dot(x, v, 0xa8dcf0);
    }
    // Sun-bright glitter on the drifts.
    for (int i = 0; i < W / 16; i++) {
        int age = (clock + i * 37) % 180;
        if (age < 12)
            sparkle(noise(i, 93) * W, floor_y(228 + (int)(38 * noise(i, 94))), age < 3 || age > 8 ? 1 : 2, 0xffffff);
    }
}
