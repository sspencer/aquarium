static void santa(int x, int y, int d, int r, double p) {
    for (int j = 0; j < r + 3; j++) {
        int u = x - d * j * j / (r + 3), w = r - j * 2 / 3;
        box(u - w - 1, y - j, 2 * w + 3, 1, INK);
        box(u - w, y - j, 2 * w + 1, 1, 0xb40c31);
        box(u - w / 2, y - j, w + 1, 1, 0xff293e);
    }
    int u = x - d * (r + 3), v = y - r + 1 + lround(sin(8 * p));
    box(u - 1, y - r - 2, 3, 4, 0xe71d35);
    oval(u, v, 3, 3, INK);
    oval(u, v, 2, 2, 0xfffbe9);
    box(x - r - 1, y - 2, 2 * r + 3, 6, INK);
    box(x - r, y - 1, 2 * r + 1, 4, 0xbde9ee);
    box(x - r, y - 1, 2 * r + 1, 3, 0xfffdf2);
}
static void bulb(int x, int y, int i, double p) {
    const Color glass[] = {0xff2545, 0xffca24, 0x24f89b, 0x49cfff, 0xff618a};
    const Color halo[] = {0x740915, 0x67470a, 0x045832, 0x093766, 0x5f123b};
    int k = i % 5;
    glow(x, y, 8 + round(3 * sin(13 * p + i * 2)), halo[k]);
    oval(x, y, 3, 3, INK);
    oval(x, y, 2, 2, glass[k]);
    dot(x - 1, y - 1, 0xffffff);
}
// Reindeer antlers and an elf cap share the wardrobe with the Santa hats.
static void antlers(int x, int y, int d, int r) {
    for (int s = -1; s <= 1; s += 2) {
        int u = x + s * (r / 2 + 1);
        for (int j = 0; j < r + 3; j++) {
            int v = u + s * j / 2;
            box(v - 1, y - j - 1, 3, 3, INK);
        }
        for (int j = 0; j < r + 3; j++)
            box(u + s * j / 2, y - j, 1, 1, 0xd9a066);
        for (int k = 1; k < 3; k++) {
            int v = u + s * (r * k / 3) / 2, b = y - r * k / 3 - 1;
            box(v + (s > 0 ? 1 : -4), b - 1, 4, 3, INK);
            box(v + (s > 0 ? 1 : -3), b, 3, 1, 0xd9a066);
        }
    }
    box(x - d * 1, y, 2, 1, 0xd9a066);
}
static void elf_cap(int x, int y, int d, int r, double p) {
    for (int j = 0; j < r + 4; j++) {
        int u = x - d * j * j / (r + 5), w = r - j * 3 / 4;
        if (w < 0)
            w = 0;
        box(u - w - 1, y - j, 2 * w + 3, 1, INK);
        box(u - w, y - j, 2 * w + 1, 1, j / 2 % 2 ? 0x1fae62 : 0x128048);
    }
    int u = x - d * (r + 3), v = y - r - 3 + lround(sin(8 * p));
    oval(u, v, 2, 2, INK);
    oval(u, v, 1, 1, 0xffd84a);
    box(x - r - 1, y - 1, 2 * r + 3, 4, INK);
    box(x - r, y, 2 * r + 1, 2, 0xe8304a);
}
static void garland(double p) {
    int swags = (int)lround(W / 120.0);
    if (swags < 2)
        swags = 2;
    double swag_w = (double)W / swags;
    for (int x = 0; x < W; x++) {
        double t = fmod(x, swag_w) / swag_w;
        int y = lround(4 + 52 * t * (1 - t));
        box(x, y - 2, 1, 5, 0x052531);
        box(x, y - 1, 1, 2 + x % 3, 0x107552);
        if (x % 4 < 2)
            box(x, y - 2, 1, 2, 0x51bd79);
        if (x % 12 == 6) {
            box(x, y + 2, 1, 4, INK);
            bulb(x, y + 7, x / 12, p);
        }
    }
    for (int i = 1; i < swags; i++) {
        int x = (int)lround(i * swag_w);
        for (int s = -1; s <= 1; s += 2) {
            oval(x + s * 5, 6, 5, 4, 0xb41035);
            oval(x + s * 6, 5, 3, 2, 0xff3546);
            for (int j = 0; j < 10; j++)
                box(x + s * (2 + j / 2) - 1, 7 + j, 3, 1, 0xe31e36);
        }
        oval(x, 6, 2, 3, 0xffcb43);
    }
    // Stockings hung by the ice with care.
    for (int i = 0; i < swags; i++) {
        int x = (int)lround((i + .5) * swag_w), y = 19;
        int swing = lround(1.6 * sin(3 * p + i));
        Color wool = i % 2 ? 0x1c9a5c : 0xd8283f, dark = mix(wool, 0x20103a, .35);
        box(x - 5 + swing / 2, y, 11, 6, INK);
        box(x - 4 + swing / 2, y + 1, 9, 4, 0xfffaf0);
        box(x - 4 + swing, y + 6, 9, 11, INK);
        box(x - 3 + swing, y + 6, 7, 10, wool);
        box(x + 2 + swing, y + 6, 2, 9, dark);
        oval(x + 3 + swing, y + 17, 7, 4, INK);
        oval(x + 3 + swing, y + 17, 6, 3, wool);
        oval(x - 2 + swing, y + 18, 2, 2, 0xffd84a);
        oval(x + 8 + swing, y + 17, 2, 2, 0xffd84a);
        box(x - 1 + swing, y + 9, 3, 3, 0xffd84a);
    }
}
static void tree(int x, int y, int h, double p) {
    // Extend through the lowest tier even on the taller tree.
    sand_shadow(x, y + 1, 24, 6, .9);
    box(x - 5, y - h / 3, 11, h / 3 + 1, INK);
    box(x - 4, y - h / 3, 9, h / 3, 0x883c2f);
    box(x - 3, y - h / 3, 3, h / 3, 0xd97b3e);
    box(x - 9, y - 3, 19, 4, 0x492039);
    box(x - 8, y - 3, 17, 2, 0xfab348);
    for (int tier = 3; tier >= 0; tier--) {
        int top = y - h + tier * h / 6;
        int length = h / 3;
        for (int j = 0; j < length; j++) {
            int w = (int)(j * (.48 + .16 * tier));
            int u = x + lround((1. - tier / 4.) * 2 * sin(3 * p + j * .08));
            for (int k = -w; k <= w; k++) {
                int v = top + j - abs(k) / 5 + (abs(k) % 5) / 3;
                Color c = k < 0 ? 0x0a9255 : 0x066744;
                if (j > length - 5)
                    c = 0x034031;
                if (j < length - 5 && j > length - 9)
                    c = 0x60cd94;
                if (j == length - 8)
                    c = 0xc9fff1;
                dot(u + k, v, c);
            }
        }
        for (int j = -tier - 1; j <= tier + 1; j += 2)
            bulb(x + j * 5, top + length - 13 - abs(j), tier * 7 + j + 6, p);
    }
    int v = y - h;
    glow(x, v, 17, 0x805100);
    for (int j = -7; j <= 7; j++) {
        int w = abs(j) < 2 ? 7 : abs(j) < 4 ? 3 : 1;
        box(x - w, v + j, 2 * w + 1, 1, 0xffbd19);
    }
    oval(x, v, 3, 3, 0xfff9a2);
}
static void holly_bush(int x, int y, double p) {
    for (int i = 0; i < 9; i++) {
        double a = i * 2.4 + .13 * sin(3 * p + i);
        for (int j = 0; j < 17; j++) {
            int u = x + j * cos(a), v = y + j * sin(a);
            int r = (int)(sin(j * .185) * 4) + (j % 5 == 0);
            oval(u, v, r + 1, r + 1, 0x063e34);
            if (r)
                oval(u, v, r, r, i % 2 ? 0x11a858 : 0x56c44d);
            dot(u, v, 0xc5e878);
        }
    }
    for (int i = 0; i < 3; i++) {
        int u = x + i * 6 - 6, v = y + 4 * (i % 2);
        oval(u, v, 4, 4, INK);
        oval(u, v, 3, 3, 0xef1537);
        dot(u - 1, v - 1, 0xffddaa);
    }
}
static void parcel(int x, int y, int w, Color paper, Color ribbon) {
    static const Color wraps[][2] = {{0xc51a41, 0xffcf44}, {0x098b79, 0xfff2cd}, {0xffaf2c, 0xc91b43},
                                     {0x8341ae, 0xffda56}, {0x2f72d9, 0xf2f8ff}, {0xe03a86, 0xfff7fb}};
    if (scene.on) {
        const Color *wrap = wraps[vary(800 + x, 6)];
        paper = wrap[0];
        ribbon = wrap[1];
        w += (int)vary(900 + x, 5) - 2;
    }
    sand_shadow(x, y + 1, w, 5, .92);
    gift(x, y, w, paper, ribbon);
}

// A signpost for anyone navigating by starfish.
static void north_pole(int x, int y) {
    sand_shadow(x, y + 1, 14, 4, .6);
    for (int j = 0; j < 46; j++) {
        box(x - 3, y - j, 7, 1, INK);
        box(x - 2, y - j, 5, 1, (j + 100) / 5 % 2 ? 0xf2f8ff : 0xe8304a);
    }
    oval(x, y - 48, 5, 5, INK);
    oval(x, y - 48, 4, 4, 0xffd84a);
    dot(x - 1, y - 50, 0xffffff);
    box(x - 24, y - 42, 49, 17, INK);
    box(x - 23, y - 41, 47, 15, 0x9c6234);
    box(x - 23, y - 41, 47, 1, 0xd99a5c);
    text("NORTH POLE", x + 1, y - 36, 1, 0xffffff);
    for (int i = -24; i <= 24; i++)
        box(x + i, y - 44, 1, 3 + (i * i * 7 + 3) % 3, 0xf4fbff);
    oval(x, y + 1, 10, 3, 0xf4fbff);
}
static void nutcracker(int x, int y, double p) {
    int jaw = sin(5 * p) > .3 ? 2 : 0;
    sand_shadow(x, y + 1, 12, 3, .6);
    for (int s = -1; s <= 1; s += 2) {
        box(x + s * 4 - 3, y - 12, 6, 13, INK);
        box(x + s * 4 - 2, y - 12, 4, 7, 0xf2f8ff);
        box(x + s * 4 - 2, y - 5, 4, 5, 0x2b2f45);
        box(x + s * 10 - 2, y - 27, 5, 14, INK);
        box(x + s * 10 - 1, y - 26, 3, 9, 0xd8283f);
        box(x + s * 10 - 1, y - 17, 3, 3, 0xffd2b0);
    }
    box(x - 8, y - 28, 17, 17, INK);
    box(x - 7, y - 27, 15, 15, 0xd8283f);
    box(x - 7, y - 15, 15, 2, 0x2b2f45);
    for (int i = 0; i < 3; i++) {
        box(x - 5, y - 25 + 3 * i, 11, 1, 0xffd84a);
        dot(x, y - 25 + 3 * i, 0xffffff);
    }
    box(x - 7, y - 42, 15, 15, INK);
    box(x - 6, y - 41, 13, 13, 0xffd2b0);
    box(x - 4, y - 38, 2, 3, INK);
    box(x + 3, y - 38, 2, 3, INK);
    box(x - 5, y - 34, 11, 2, 0xffffff);
    box(x - 3, y - 32, 7, 2 + jaw, INK);
    box(x - 2, y - 32, 5, 1, 0xffffff);
    box(x - 3, y - 30 + jaw, 7, 3, 0xffffff);
    box(x - 8, y - 56, 17, 15, INK);
    box(x - 7, y - 55, 15, 13, 0x23417e);
    box(x - 7, y - 46, 15, 2, 0xffd84a);
    oval(x, y - 50, 2, 2, 0xffd84a);
    oval(x, y - 57, 4, 2, 0xe8304a);
    box(x - 8, y - 57, 17, 2, 0xf4fbff);
}
// The Reef Express, right on time every thirty seconds.
static void train(long clock) {
    int t = clock % FRAMES, d = clock / FRAMES % 2 ? -1 : 1, rail = floor_y(230);
    for (int x = 0; x < W; x++) {
        if (x % 9 < 4)
            box(x, rail + 1, 1, 3, 0x6d4a4a);
        dot(x, rail, 0x8fa4bd);
    }
    double q = (t - 120) / 560.;
    if (q <= 0 || q >= 1)
        return;
    int head = lround(mixd(-20, W + 170, q)), wheel = t / 3 % 2;
    static const Color cars[] = {0xd8283f, 0x1c9a5c, 0xf0a52c, 0x3f7fd8};
    for (int k = 3; k >= 0; k--) {
        int off = head - 38 - k * 29, x = d > 0 ? off : W - off;
        box(x - 15, rail - 5, 31, 2, INK);
        paint(icons[k % 2 ? TREAT : PRESENT], x - 6, rail - 18, 1, 1);
        paint(icons[k % 2 ? PRESENT : STAR], x + 5, rail - 17, 1, 1);
        box(x - 12, rail - 15, 25, 12, INK);
        box(x - 11, rail - 14, 23, 10, cars[k]);
        box(x - 11, rail - 14, 23, 1, 0xfff0c0);
        box(x - 11, rail - 7, 23, 1, mix(cars[k], INK, .4));
        for (int s = -1; s <= 1; s += 2) {
            oval(x + s * 7, rail - 2, 3, 3, INK);
            oval(x + s * 7, rail - 2, 1, 1, wheel ? 0xffd84a : 0xc4dcec);
        }
    }
    int x = d > 0 ? head : W - head;
    for (int i = 0; i < 40; i++)
        for (int j = -3 - i / 6; j <= 3 + i / 6; j++)
            add_light(x + d * (19 + i), rail - 11 + j, 0x9a8a40, .6 * (1 - i / 40.));
    hbox(x, d, -16, rail - 29, 15, 26, INK);
    hbox(x, d, -15, rail - 27, 13, 23, 0xd8283f);
    hbox(x, d, -13, rail - 24, 9, 8, 0xffe08a);
    hbox(x, d, -18, rail - 31, 19, 4, INK);
    hbox(x, d, -17, rail - 31, 17, 2, 0xf4fbff);
    hbox(x, d, -2, rail - 18, 21, 15, INK);
    hbox(x, d, -2, rail - 17, 20, 13, 0x1c7a50);
    hbox(x, d, -2, rail - 16, 20, 2, 0x5fd08a);
    hbox(x, d, 5, rail - 17, 2, 13, 0xffd84a);
    hbox(x, d, 11, rail - 27, 6, 10, INK);
    hbox(x, d, 10, rail - 29, 8, 3, 0xffd84a);
    hbox(x, d, 17, rail - 13, 3, 5, 0xffffc0);
    for (int i = 0; i < 6; i++)
        hbox(x, d, 18 + i, rail - 6 + i, 1, 6 - i, 0xe8304a);
    for (int k = 0; k < 3; k++) {
        int u = x + d * (-10 + k * 11);
        oval(u, rail - 3, 4, 4, INK);
        oval(u, rail - 3, 3, 3, 0xd8283f);
        box(u - (wheel ? 2 : 0), rail - 3 - (wheel ? 0 : 2), wheel ? 5 : 1, wheel ? 1 : 5, 0xffd84a);
    }
    bubbles_from(x + d * 13, rail - 31, t, 7);
}

static void holiday_reef(double p) {
    north_pole(xedge_l(150), floor_y(239));
    nutcracker(xedge_r(334), floor_y(240), p);
    tree(xedge_l(68), floor_y(242), tall(20, scene.flip ? 84 : 116), p);
    tree(xedge_r(412), floor_y(242), tall(21, scene.flip ? 116 : 84), p + .8);
    holly_bush(xedge_l(26), floor_y(224), p);
    // Stagger two clusters beneath the boughs, leaving the stands visible.
    parcel(xedge_l(46), floor_y(244), 18, 0xc51a41, 0xffcf44);
    parcel(xedge_l(88), floor_y(245), 14, 0x098b79, 0xfff2cd);
    parcel(xedge_l(54), floor_y(251), 11, 0xffaf2c, 0xc91b43);
    parcel(xedge_r(394), floor_y(245), 14, 0x10a78c, 0xffdf56);
    parcel(xedge_r(432), floor_y(245), 17, 0xe73045, 0xffedb6);
    parcel(xedge_r(423), floor_y(252), 11, 0x8341ae, 0xffda56);
    if (W >= 720) {
        if (!clearing(W / 4 + 43)) {
            holly_bush(W / 4 + 35, floor_y(236), p + 1.2);
            parcel(W / 4 + 52, floor_y(249), 12, 0x1ea46c, 0xffef97);
        }
        if (!clearing(W - W / 4 - 43)) {
            holly_bush(W - W / 4 - 35, floor_y(237), p + 2.1);
            parcel(W - W / 4 - 52, floor_y(249), 13, 0xe73045, 0xffdf56);
        }
    }
}
// A jack-in-the-box star rises on a spring beneath the crab's claw.
static void surprise(int x, int y, double lift, double p) {
    box(x - 13, y - 20, 27, 21, INK);
    box(x - 12, y - 19, 25, 19, 0xb21347);
    box(x - 11, y - 16, 19, 16, 0xf3274d);
    box(x - 2, y - 19, 5, 19, 0xffcd32);
    box(x - 10, y - 20, 21, 3, 0x601040);
    int h = lround(26 * lift);
    if (h > 4) {
        int cy = y - 18 - h / 2;
        for (int j = 0; j < h / 2; j++)
            box(x + lround(2 * sin(j * 1.5)), cy + j, 2, 1, 0x66325a);
        int r = h / 3;
        glow(x, cy, r * 2, 0x844005);
        for (int j = -r; j <= r; j++)
            for (int i = -r; i <= r; i++) {
                double a = atan2(i, -j);
                if (hypot(i, j) <= r * (.73 + .25 * cos(5 * a)))
                    dot(x + i, cy + j, 0xffdf43);
            }
        if (h > 19) {
            box(x - 2, cy - 1, 1, 3, INK);
            box(x + 2, cy - 1, 1, 3, INK);
            for (int j = 0; j < 7; j++) {
                double a = tau * j / 7 + p;
                int u = x + 15 * cos(a), v = cy + 12 * sin(a);
                box(u - 1, v, 3, 1, 0xffffcc);
                box(u, v - 1, 1, 3, 0xffffcc);
            }
        }
    }
    int v = y - 22 - lround(6 * lift);
    x -= lround(31 * lift);
    box(x - 15, v - 2, 31, 7, INK);
    box(x - 14, v - 1, 29, 5, 0xff3d50);
    box(x - 2, v - 1, 5, 5, 0xffea72);
    for (int i = -1; i <= 1; i += 2) {
        oval(x + i * 4, v - 4, 5, 3, 0xffbf26);
        oval(x + i * 4, v - 4, 2, 1, 0x8e2440);
    }
}
