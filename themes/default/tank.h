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
static int left_pillar_x(void) {
    return W < 360 ? (int)lround(66.0 * W / REF_W) : 66;
}
static int right_pillar_x(void) {
    return W < 360 ? (int)lround(413.0 * W / REF_W) : W - 67;
}
static int left_lantern_x(void) {
    return W < 360 ? (int)lround(107.0 * W / REF_W) : 107;
}
static int right_lantern_x(void) {
    return W < 360 ? (int)lround(372.0 * W / REF_W) : W - 108;
}
static int chest_x(void) {
    return W < 620 ? (int)lround(327.0 * W / REF_W) : site_x(scene.chest);
}
// Lanterns hang on chains of different lengths from run to run.
static int hang(int k) {
    return scene.on ? (int)vary(30 + k, 61) - 25 : 0;
}
static int middle_lantern(void) {
    return W >= 740 && (!scene.on || vary(33, 3));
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
// A mossy column. One of the pair has lost its top to the ages.
static void pillar(int x, int broken) {
    int base = floor_y(230), plinth = floor_y(209);
    int cap = (int)lround(water_y(broken ? 92 : 42));
    for (int y = broken ? cap : -5; y < base; y += 15)
        stone(x - 13, y, 26, 15, 1);
    for (int i = -13; broken && i < 13; i++) {
        int bite = 3 + pick(5) + abs(i + 4) / 2;
        for (int j = -1; j < bite; j++)
            if ((unsigned)(x + i) < (unsigned)W && (unsigned)(cap + j) < (unsigned)H)
                memcpy(px(screen, x + i, cap + j), px(deep, x + i, cap + j), 3);
        dot(x + i, cap + bite, 0x9a9cc0);
    }
    for (int j = 0; j < 3; j++) {
        if (!broken)
            stone(x - 20 + j * 2, cap + j * 8, 40 - j * 4, 8, 1);
        stone(x - 16 - j * 3, plinth + j * 9, 32 + j * 6, 9, 1);
    }
    for (int i = 0; i < 12; i++) {
        int u = x - 15 + pick(29), v = broken ? cap + 16 + pick(20) : cap;
        box(u, v, 2, 3 + pick(13), 0x1a7064);
        box(u, v, 2, 2, 0x54c98a);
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
// Windows still burning in the drowned city, so they can flicker.
static struct {
    int x, y;
} windows[360];
static int window_count;
static void window_at(int x, int y) {
    if (window_count < 360 && (unsigned)x < (unsigned)W && (unsigned)y < (unsigned)H) {
        windows[window_count].x = x;
        windows[window_count++].y = y;
    }
}
// One tower of the skyline: flat, domed, spired or crenellated.
static void tower(int x, int base, int w, int h, int top, Color c, Color rim) {
    int y = base - h;
    box(x, y, w, h, c);
    box(x, y, 1, h, rim);
    if (top == 0) {
        oval(x + w / 2, y, w / 2 + 1, w / 2 + 1, rim);
        oval(x + w / 2 + 1, y, w / 2, w / 2, c);
        box(x + w / 2, y - w / 2 - 6, 1, 6, rim);
    } else if (top == 1) {
        for (int j = 0; j < w * 2; j++) {
            box(x + w / 2 - j / 4, y - w * 2 + j, j / 2 + 1, 1, c);
            dot(x + w / 2 - j / 4, y - w * 2 + j, rim);
        }
    } else if (top == 2)
        for (int i = -1; i <= w; i += 5) {
            box(x + i, y - 4, 3, 5, c);
            box(x + i, y - 4, 3, 1, rim);
        }
    else {
        box(x - 2, y, w + 4, 3, c);
        box(x - 2, y, w + 4, 1, rim);
    }
    for (int j = 7; j < h - 8; j += 9)
        for (int i = 4; i < w - 3; i += 6)
            if (pick(3) == 0) {
                window_at(x + i, y + j);
                window_at(x + i, y + j + 1);
            }
}
// The palace of whoever used to run this place.
static void palace(int x, int base, Color c, Color rim) {
    for (int k = 0; k < 4; k++) {
        box(x - 70 + k * 5, base - 5 * (k + 1), 140 - k * 10, 5, c);
        box(x - 70 + k * 5, base - 5 * (k + 1), 140 - k * 10, 1, rim);
    }
    int y = base - 62;
    box(x - 52, y, 105, 9, c);
    box(x - 52, y, 105, 1, rim);
    for (int i = -48; i <= 44; i += 13) {
        box(x + i, y + 9, 6, 34, c);
        box(x + i, y + 9, 1, 34, rim);
        box(x + i - 1, y + 9, 8, 2, rim);
        if (i < 40)
            for (int j = 0; j < 3; j++)
                window_at(x + i + 9, y + 34 + j);
    }
    for (int j = 0; j < 17; j++) {
        int w = 50 - j * 3 + (j > 12 ? 0 : 0);
        box(x - w, y - j, 2 * w + 1, 1, c);
        box(x - w, y - j, 3, 1, rim);
    }
    oval(x, y - 16, 23, 22, rim);
    oval(x + 1, y - 15, 22, 21, c);
    for (int k = -2; k <= 2; k++)
        for (int j = 0; j < 18; j++)
            dot(x + lround(k * 8 * cos(j * .075)), y - 16 - j, mix(c, rim, .5));
    box(x, y - 50, 1, 13, rim);
    oval(x, y - 50, 2, 2, rim);
}
// A galleon that took the scenic route.
static void galleon(int x, int base) {
    const Color hull = 0x3a3554, plank = 0x282542, rim = 0x7d6f92, sail = 0x5d83a4, rope = 0x51678c;
    for (int k = 0; k < 3; k++) {
        int mx = x - 40 + k * 36, h = k == 1 ? 104 : k ? 58 : 82;
        int foot = base - 30 + (mx - x) / 6, tip_x = mx + h / 5, tip = foot - h;
        limb(mx, foot, tip_x, tip, 1, 0x564a68);
        for (int yard = 0; yard < (k == 2 ? 1 : 2); yard++) {
            double t = .52 + .32 * yard;
            int cx = lround(mixd(mx, tip_x, t)), cy = lround(mixd(foot, tip, t)), half = 21 - yard * 6;
            // Torn canvas still catching a current.
            for (int i = -half; i <= half; i++) {
                int drop = 18 - yard * 4 - i * i / 60 - (int)(9 * noise(i + 60, k * 4 + yard));
                if (noise((i + 60) / 5, k + yard * 7) < .26)
                    drop = 3;
                box(cx + i, cy + i / 6, 1, drop, i % 9 == 0 ? mix(sail, plank, .4) : i < 0 ? sail : mix(sail, 0x1c4470, .3));
            }
            for (int i = -half - 3; i <= half + 3; i++)
                box(cx + i, cy + i / 6 - 1, 1, 2, 0x564a68);
        }
        for (int j = 0; j < h; j += 1)
            if (k < 2)
                dot(lround(mixd(tip_x, mx + 38, (double)j / h)), tip + j, rope);
    }
    for (int i = -66; i <= 70; i++) {
        double sheer = i * i / 230. + (i > 48 ? (i - 48) * .5 : 0);
        int top = base - 26 + i / 6 - lround(sheer) - (i < -36 ? 16 : i < -24 ? 6 : 0);
        for (int y = top; y < base + 6; y++) {
            int row = (y - i / 6 - base + 200) % 6;
            Color c = row == 0 ? plank : hull;
            if ((i + 90 + (y - i / 6 - base + 200) / 6 * 11) % 23 == 0)
                c = plank;
            dot(x + i, y, y < top + 2 ? rim : c);
        }
        if (i < -36 && i % 5 == 0)
            box(x + i, top - 5, 1, 5, rim);
        if (i < -36)
            dot(x + i, top - 5, rim);
    }
    limb(x + 66, base - 34, x + 92, base - 48, 1, 0x564a68);
    // The breach that ended the voyage.
    for (int j = -11; j <= 11; j++)
        for (int i = -17; i <= 17; i++)
            if (i * i / 270. + j * j / 110. < .8 + .35 * noise(i / 3 + 40, j / 3 + 40))
                dot(x + 24 + i, base - 6 + j, 0x100f26);
    for (int k = 0; k < 3; k++)
        limb(x + 12 + k * 11, base - 16, x + 14 + k * 11, base + 5, 0, 0x564a68);
    for (int k = 0; k < 4; k++) {
        int u = x - 54 + k * 14, v = base - 13 + (k * 14 - 54) / 6 - (k == 0 ? 9 : 0);
        box(u - 3, v - 3, 7, 7, plank);
        box(u - 3, v - 4, 7, 1, rim);
        for (int j = -1; j <= 1; j++)
            window_at(u, v + j);
    }
}
// A sea god up to his beard in sand, still holding the trident.
static void colossus(int x, int base) {
    const Color rock = 0x47678a, lit = 0x7fa6bd, dark = 0x2a4468;
    limb(x + 36, base, x + 32, base - 92, 2, dark);
    limb(x + 20, base - 90, x + 44, base - 91, 2, dark);
    for (int k = -1; k <= 1; k++) {
        limb(x + 32 + k * 12, base - 90, x + 32 + k * 12, base - 108 - (k == 0) * 5, 1, rock);
        box(x + 30 + k * 12, base - 108 - (k == 0) * 5, 5, 3, lit);
    }
    oval(x + 35, base - 40, 6, 9, rock);
    for (int k = 0; k < 4; k++)
        box(x + 29, base - 47 + 4 * k, 10, 3, lit), box(x + 29, base - 45 + 4 * k, 12, 1, dark);
    oval(x, base - 38, 25, 30, dark);
    oval(x - 1, base - 39, 23, 28, rock);
    oval(x - 7, base - 44, 13, 18, mix(rock, lit, .45));
    box(x - 24, base - 66, 48, 8, dark);
    for (int k = -2; k <= 2; k++)
        for (int j = 0; j < 14; j++)
            box(x + k * 10 - (14 - j) / 4, base - 65 - 14 + j, (14 - j) / 100 + j / 3 + 1, 1, j < 3 ? lit : rock);
    box(x - 23, base - 65, 46, 5, rock);
    box(x - 23, base - 65, 46, 1, lit);
    for (int s = -1; s <= 1; s += 2) {
        box(x + s * 10 - 6, base - 51, 12, 3, dark);
        box(x + s * 10 - 5, base - 47, 10, 4, dark);
        box(x + s * 10 - 4, base - 46, 8, 1, lit);
    }
    for (int j = 0; j < 14; j++)
        box(x - 2 - j / 6, base - 48 + j, 4 + j / 3, 1, j == 13 ? dark : lit);
    for (int i = -24; i <= 24; i++) {
        int length = 34 - i * i / 26 + lround(3 * sin(i * .9));
        for (int j = 0; j < length; j++)
            dot(x + i, base - 29 + abs(i) / 7 + j, (i + lround(2 * sin(j * .4)) + 60) % 6 < 2 ? dark : (i + 60) % 6 < 4 ? rock : lit);
    }
    box(x - 7, base - 28, 15, 2, dark);
    for (int i = 0; i < 26; i++) {
        int u = x - 24 + pick(48), v = base - 74 + pick(12);
        box(u, v, 2, 2 + pick(9), i % 2 ? 0x2c7a6c : 0x4bb084);
    }
}
static void scenery(void) {
    ensure_canvas();
    window_count = 0;
    static const double at[] = {0, .14, .42, .74, 1.01};
    static const Color water[] = {0x35aebc, 0x1b82a6, 0x125384, 0x12386b, 0x172756};
    gradient(at, water, 26);
    // Daylight pools where the sun meets the surface.
    int sun = W * 41 / 100;
    glow(sun, -14, 110, 0x24402c);
    glow(sun, -10, 52, 0x3c4a30);
    int ground = floor_y(231);
    for (int layer = 0; layer < 2; layer++) {
        Color c = layer ? 0x1a4f80 : 0x1d6694, rim = layer ? 0x3a86ac : 0x3488b0;
        int count = W / (layer ? 34 : 25);
        for (int i = 0; i < count; i++) {
            int w = 11 + pick(layer ? 18 : 12), h = 42 + pick(layer ? 48 : 88);
            tower(W * i / count + pick(16) - 6, ground, w, h, pick(4), c, rim);
        }
        if (!layer)
            palace(W / 2, ground - 6, 0x1b5a8a, 0x4a9cbc);
    }
    memcpy(deep, screen, frame_bytes());
    int city = window_count;
    if (scene.on) {
        int arch_y = (int)lround(water_y(113));
        if (arch_y < 60)
            arch_y = 60;
        int col_top = arch_y - 8;
        int col_h = floor_y(230) - col_top;
        int gap = scene.on ? scene.gap : 115, r = gap / 2;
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
    }

    // Nearer the glass: a reef ridge, the wreck and the fallen god.
    for (int x = 0; x < W; x++) {
        int h = 13 + 7 * sin(x * .037) + 4 * sin(x * .11 + 1) + 3 * noise(x / 4, 2);
        for (int j = 0; j < h; j++)
            dot(x, ground - h + j, j < 2 ? 0x3c7c98 : noise(x / 3, j / 2 + 90) < .2 ? 0x24507c : 0x1c4169);
    }
    galleon((int)lround(W * (W < 360 ? .40 : .325)), floor_y(230));
    if (W >= 400)
        colossus((int)lround(W * .575), floor_y(229));
    // Rippled sand, cool at the horizon and golden by the glass.
    int sand_top = floor_y(222);
    for (int x = 0; x < W; x++) {
        int y = sand_top + 3 * sin(x * .045) + 3 * cos(x * .019 + 1);
        for (int j = y; j < H; j++) {
            double t = fmin(1, (double)(j - y) / 42);
            double ripple = sin(j * .75 + 2.2 * sin(x * .035) + x * .05) + .5 * sin(x * .021 + j * .2);
            Color c = mix(0x5b8a9c, 0xe3b878, fmin(1, fmax(0, t * .95 + .09 * ripple)));
            if (pick(17) == 0)
                c = mix(c, pick(2) ? 0xfff0c0 : 0x5a5a70, .45);
            dot(x, j, j == y ? 0xa8ccc4 : c);
        }
    }
    int lp = left_pillar_x(), rp = right_pillar_x();
    int ll = left_lantern_x(), rl = right_lantern_x();
    int lh = (int)lround(water_y(65)), rh = (int)lround(water_y(83));
    for (int i = 0; i < 2; i++) {
        int x = i ? rp : lp;
        pillar(x, i);
        chain(i ? rl : ll, (i ? rh : lh) + hang(i));
    }
    if (middle_lantern())
        chain(W / 2, (int)lround(water_y(72)) + hang(2));
    // Fallen blocks, half swallowed by the seabed.
    int blocks = 5 + W / 90;
    for (int i = 0; i < blocks; i++) {
        int x = pick(W), y = floor_y(226) + pick(16), w = 14 + pick(15), h = 14 + pick(6);
        // Restore the sand over each foot, heaped a little at the corners.
        veil_begin(x - 1, y - h, w + 2, h + 4);
        stone(x, y - h + 3, w, h, 1);
        for (int k = 0; k < veil.w; k++) {
            int heap = 4 + noise(k + x, 3) * 2 + 9. * (k - w / 2) * (k - w / 2) / (w * w / 2.);
            for (int j = veil.h - heap; j < veil.h; j++)
                if (j >= 0)
                    memcpy(px(screen, veil.x + k, veil.y + j), veil.rgb + (j * veil.w + k) * 3, 3);
        }
    }
    for (int i = 0; i < W / 12; i++) {
        int x = pick(W), y = floor_y(232) + pick(34), kind = pick(5);
        if (kind == 0) {
            static const Color stars[] = {0xff7a5c, 0xe85a8a, 0xffb84a};
            Color c = stars[pick(3)];
            box(x - 3, y, 7, 2, c);
            box(x - 1, y - 2, 3, 5, c);
            dot(x - 2, y + 2, c), dot(x + 2, y + 2, c);
            dot(x, y, 0xfff0d0);
        } else if (kind == 1) {
            oval(x, y, 3, 2, 0x8a6a70);
            oval(x, y - 1, 2, 1, 0xffe4d8);
        } else {
            oval(x, y, 2 + pick(3), 2, 0x6a6a84);
            box(x - 1, y - 1, 3, 1, 0xa8a8bc);
        }
    }
    relics(floor_y(231));
    chest(chest_x(), floor_y(222));
    memcpy(backdrop, screen, frame_bytes());
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            *mask_px(opening, i, j) = memcmp(px(deep, i, j), px(screen, i, j), 3) == 0;
    tint_scene();
    // Forget the city windows that something nearer now covers.
    int kept = 0;
    for (int i = 0; i < window_count; i++)
        if (i >= city || *mask_px(opening, windows[i].x, windows[i].y))
            windows[kept++] = windows[i];
    window_count = kept;
}
// The part of the backdrop that is still inhabited.
static void city_life(long clock, double p) {
    for (int i = 0; i < window_count; i++)
        if (hash(windows[i].x, windows[i].y / 3 + clock / 210) % 7) {
            int flicker = hash(i / 2, clock / 5) % 11 == 0;
            dot(windows[i].x, windows[i].y, flicker ? 0xd98a3a : 0xffc766);
        }
    // Broken light along the underside of the surface.
    for (int i = 0; i < W * 13 / 48; i++) {
        int u = (i * 103) % W + 7 * sin(4 * p + i), v = 1 + (i * 17) % 19 + 2 * cos(5 * p + i);
        box(u, v, 3 + i % 11 + 3 * sin(i + 6 * p), 1, i % 3 ? 0x5fd8d4 : 0xc6fff0);
    }
    // Distant shoals wheel around the spires.
    for (int k = 0; k < 3; k++)
        for (int i = 0; i < 17; i++) {
            double a = (k % 2 ? -2 : 2) * p + k * 2.1 + i * .045 + .05 * sin(i * 2.4);
            int x = W * (.24 + .27 * k) + W * .17 * cos(a) + 5 * sin(i * 1.9), y = water_y(74 + 22 * k) + 17 * sin(a) + 6 * cos(i * 2.7);
            if ((unsigned)x < (unsigned)W - 2 && (unsigned)y < (unsigned)H && *mask_px(opening, x, y) && *mask_px(opening, x + 2, y))
                box(x, y, 2 + i % 2, 1, 0x7cc4d4);
        }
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
