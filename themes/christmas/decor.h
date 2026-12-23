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
static void gift(int x, int y, int w, Color paper, Color ribbon) {
    box(x - w / 2 - 1, y - w, w + 2, w + 1, INK);
    box(x - w / 2, y - w + 2, w, w - 3, paper);
    box(x - w / 2 - 1, y - w + 5, w + 2, 1, INK);
    box(x - 1, y - w, 3, w, ribbon);
    for (int i = -1; i <= 1; i += 2) {
        oval(x + i * 3, y - w - 2, 3, 2, ribbon);
        dot(x + i * 3, y - w - 2, INK);
    }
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

static void holiday_reef(double p) {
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
