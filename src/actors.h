// The traveling cast. Every actor is a pure function of position and clock, so
// scenes can place them anywhere and stills can start on any frame.

// A guest star from this theme's fish. face runs -1..1 through the turn.
static void guest(int k, int x, int y, double face, double scale, double clock) {
    int dir = face < 0 ? -1 : 1, w = widths[k], h = heights[k];
    int width = fmax(3, lround(w * scale * fmax(.2, fabs(face)))), height = lround(h * scale);
    fish_body(sprites[k], w, h, palettes[k], x, y, dir, width, height, 0, scale * 2, clock * .35);
    if (k == 2)
        return;
    Fitting fit = measure(sprites[k], w, h, width, height);
    dress(k, x + dir * fit.hat_x, y + fit.hat_y, dir, lround(scale * 4), clock * .1);
}

// One of the many tiny fish that make up a living picture.
static void minnow(int x, int y, int d, Color c, int beat) {
    Color shade = mix(c, 0x0b2450, .4), light = mix(c, 0xffffff, .4);
    int flick = beat / 3 & 1;
    hbox(x, d, -3, y - 3, 7, 7, INK);
    hbox(x, d, -5, y - 3 + flick, 9, 5, INK);
    hbox(x, d, -2, y - 2, 5, 5, c);
    hbox(x, d, 3, y - 1, 1, 3, c);
    hbox(x, d, -1, y - 2, 3, 1, light);
    hbox(x, d, -2, y + 2, 5, 1, shade);
    hbox(x, d, -4, y - 2 + flick, 2, 3, shade);
    hbox(x, d, 1, y - 1, 1, 2, INK);
}

static void octopus(int x, int y, double c, Color skin, double reach, int blink, int look) {
    Color dark = mix(skin, 0x30104a, .45), light = mix(skin, 0xffffff, .45);
    for (int layer = 1; layer >= 0; layer--)
        for (int k = 0; k < 8; k++) {
            double b = k - 3.5;
            int s = b < 0 ? -1 : 1, raised = reach > 0 && (k < 2 || k > 5);
            for (int j = 0; j <= 22; j++) {
                double t = j / 22., u, v;
                if (raised) {
                    double lift = reach * (k == 1 || k == 6 ? .75 : 1);
                    u = s * (8 + 17 * t + 3 * sin(c * .16 + k)) + s * (k == 1 || k == 6 ? 5 : 0) * t;
                    v = 3 + 9 * sin(t * 3) - lift * 25 * t * t + 2 * sin(c * .22 + k * 2);
                } else {
                    u = b * 3 + b * t * t * 5.5 + 2.6 * t * sin(c * .13 + j * .3 + k);
                    v = 3 + 17 * sin(t * 1.9);
                }
                int r = lround(2.6 * (1 - t * .8)) + layer;
                oval(x + lround(u), y + lround(v), r, r, layer ? INK : k % 2 ? dark : skin);
                if (!layer && j % 4 == 1 && t < .85)
                    dot(x + lround(u), y + lround(v) + 1, light);
            }
        }
    int breathe = lround(sin(c * .09));
    oval(x, y - 9, 14, 13 + breathe, INK);
    oval(x, y - 9, 13, 12 + breathe, dark);
    oval(x - 1, y - 11, 11, 10 + breathe, skin);
    oval(x - 5, y - 17, 3, 2, light);
    for (int i = 0; i < 4; i++)
        oval(x + 3 + i * 2, y - 18 + i * 3, 1, 1, dark);
    for (int s = -1; s <= 1; s += 2) {
        oval(x + s * 5, y - 6, 5, 5, INK);
        oval(x + s * 5, y - 6, 4, 4, blink ? skin : 0xffffff);
        if (blink)
            box(x + s * 5 - 3, y - 6, 7, 1, INK);
        else {
            box(x + s * 5 - 1 + look, y - 7, 3, 4, INK);
            dot(x + s * 5 - 1 + look, y - 7, 0xffffff);
        }
        box(x + s * 10 - 1, y - 1, 3, 2, 0xff8fa8);
    }
    box(x - 2, y + 1, 5, 1, INK);
    dot(x - 3, y, INK);
    dot(x + 3, y, INK);
    draw_hat(x, y - 20, 1, 8, c * .1);
}

// A small crab who runs errands for the bigger scenes. lift raises the claws.
static void crablet(int x, int y, double c, double lift, Color shell) {
    Color dark = mix(shell, INK, .35), light = mix(shell, 0xffffff, .4);
    for (int s = -1; s <= 1; s += 2) {
        for (int j = 0; j < 3; j++) {
            int u = x + s * (4 + 2 * j), v = y + 2 + lround(sin(c * .6 + j * 2 + s));
            box(u - 1, v, 3, 4, INK);
            box(u, v, 1, 3, dark);
        }
        int u = x + s * 10, v = y - 2 - lround(9 * lift + sin(c * .2 + s));
        limb(x + s * 6, y, u, v, 1, dark);
        oval(u, v - 1, 4, 3, INK);
        oval(u, v - 1, 3, 2, shell);
        box(u, v - 4, 1, 3, INK);
    }
    oval(x, y, 8, 5, INK);
    oval(x, y, 7, 4, shell);
    oval(x - 1, y - 2, 4, 1, light);
    for (int s = -1; s <= 1; s += 2) {
        oval(x + s * 3, y - 5, 2, 3, INK);
        box(x + s * 3 - 1, y - 6, 2, 3, 0xffffff);
        dot(x + s * 3, y - 5, INK);
    }
    draw_hat(x, y - 9, 1, 4, c * .1);
}

// A helmeted diver, or in the holiday tank a scuba Santa with his sack.
static void diver(int x, int y, int d, double c, double wave) {
    Color suit = HOLIDAY ? 0xd8213f : 0x2f4a73, trim = HOLIDAY ? 0xffffff : 0xffc93c;
    Color tank_color = HOLIDAY ? 0x2aa565 : 0xffc93c;
    y += lround(2 * sin(c * .08));
    for (int k = 0; k < 2; k++) {
        double kick = 5 * sin(c * .22 + k * 3.1);
        double kx = x - d * 17, ky = y + 2 + kick * .5;
        limb(x - d * 7, y + 2 + k, kx, ky, 2, suit);
        limb(kx, ky, x - d * 25, y + 2 + kick, 2, suit);
        limb(x - d * 25, y + 2 + kick, x - d * 33, y + 3 + kick * 1.7, 2, HOLIDAY ? 0x3a3f55 : 0xff8f2e);
        if (HOLIDAY)
            box(x - d * 25 - 1, y + lround(kick), 3, 5, trim);
    }
    if (HOLIDAY) {
        // The sack bounces along behind his shoulders.
        int sx = x - d * 9, sy = y - 11 + lround(sin(c * .16));
        oval(sx, sy, 13, 10, INK);
        oval(sx, sy, 12, 9, 0x9c6234);
        oval(sx - 2, sy - 3, 8, 5, 0xc98a4d);
        paint(icons[PRESENT], sx - d * 9, sy - 9, 1, 1);
        paint(icons[STAR], sx, sy - 11, 1, 1);
    } else {
        limb(x - d * 8, y - 8, x + d * 4, y - 8, 3, tank_color);
        oval(x + d * 6, y - 8, 1, 1, 0xffffff);
    }
    oval(x, y, 11, 6, INK);
    oval(x, y, 10, 5, suit);
    oval(x, y - 2, 8, 2, mix(suit, 0xffffff, .25));
    box(x - 1, y - 5, 3, 10, HOLIDAY ? 0x24212f : trim);
    oval(x + d * 14, y - 4, 8, 8, INK);
    oval(x + d * 14, y - 4, 7, 7, HOLIDAY ? 0xffd2b0 : suit);
    if (HOLIDAY) {
        oval(x + d * 15, y + 2, 8, 5, INK);
        oval(x + d * 15, y + 2, 7, 4, 0xffffff);
        oval(x + d * 13, y + 4, 4, 3, 0xe4eef5);
    } else
        oval(x + d * 12, y - 6, 3, 3, mix(suit, 0xffffff, .3));
    hbox(x, d, 12, y - 8, 11, 7, INK);
    hbox(x, d, 13, y - 7, 9, 5, 0x86f0ff);
    hbox(x, d, 14, y - 6, 2, 2, 0xffffff);
    hbox(x, d, 17, y - 6, 2, 3, INK);
    hbox(x, d, 20, y - 6, 1, 3, INK);
    if (HOLIDAY)
        draw_hat(x + d * 13, y - 11, d, 7, c * .1);
    limb(x + d * 5, y + 2, x + d * 15, y + 8 - 17 * wave, 2, suit);
    oval(x + d * 17, y + 8 - lround(19 * wave), 3, 3, INK);
    oval(x + d * 17, y + 8 - lround(19 * wave), 2, 2, HOLIDAY ? 0xffffff : 0xffc93c);
    bubbles_from(x + d * 20, y - 12, (int)c, 5);
}

static void submarine(int x, int y, int d, double c) {
    Color hull = HOLIDAY ? 0xe52b46 : 0xffc52e, deep_hull = HOLIDAY ? 0x9c1236 : 0xd9791e;
    Color belt = HOLIDAY ? 0xffffff : 0xe04a3a;
    // Headlight first, so the bow covers its root.
    for (int i = 0; i < 74; i++)
        for (int j = -(4 + i / 4); j <= 4 + i / 4; j++)
            add_light(x + d * (30 + i), y + 2 + j + i / 9, 0x8a7a3a, .75 * (1 - i / 74.));
    int spin = lround(8 * fabs(sin(c * .5)));
    box(x - d * 36 - 1, y - spin, 3, 2 * spin + 1, INK);
    box(x - d * 36, y - spin, 1, 2 * spin, 0xffe9a0);
    limb(x - d * 26, y, x - d * 33, y - 10, 2, deep_hull);
    limb(x - d * 26, y, x - d * 33, y + 10, 2, deep_hull);
    box(x - 9, y - 23, 19, 13, INK);
    box(x - 8, y - 22, 17, 12, hull);
    box(x - 8, y - 22, 17, 2, mix(hull, 0xffffff, .5));
    limb(x + d * 3, y - 24, x + d * 3, y - 33, 1, 0x8c98b3);
    limb(x + d * 3, y - 33, x + d * 9, y - 33, 1, 0x8c98b3);
    oval(x + d * 11, y - 33, 1, 2, 0x86f0ff);
    oval(x, y, 31, 14, INK);
    oval(x, y, 30, 13, deep_hull);
    oval(x, y - 2, 28, 10, hull);
    oval(x - d * 2, y - 8, 18, 2, mix(hull, 0xffffff, .55));
    for (int i = -29; i <= 29; i++)
        if (!HOLIDAY || (i + 40) % 8 < 4)
            box(x + i, y + 7, 1, abs(i) < 26 ? 3 : 1, belt);
    for (int k = -1; k <= 1; k++) {
        int u = x + k * 15, v = y - 1;
        oval(u, v, 6, 6, INK);
        oval(u, v, 5, 5, 0xdce9f0);
        oval(u, v, 4, 4, 0x2f86b8);
        // The crew: three round faces taking turns to wave.
        Color face = k < 0 ? 0xff9ac4 : k ? 0x7be88f : 0xffb25c;
        int bob = lround(sin(c * .14 + k * 2));
        oval(u, v + 1 + bob, 3, 3, face);
        dot(u - 1, v + bob, INK);
        dot(u + 1, v + bob, INK);
        box(u - 1, v + 2 + bob, 3, 1, INK);
        dot(u - 2, v - 3, 0xffffff);
    }
    if (HOLIDAY) {
        dress(1, x + d * 2, y - 23, d, 6, c * .1);
        red_nose(x + d * 32, y, c * .1);
    }
    bubbles_from(x - d * 38, y - 2, (int)c, 7);
}

// Silhouettes far out in open water, drawn only where the scenery is open.
static void far_dot(int x, int y, Color c) {
    if ((unsigned)x < (unsigned)W && (unsigned)y < (unsigned)H && *mask_px(opening, x, y))
        dot(x, y, c);
}
static void whale(int x, int y, int d, double s, double c) {
    static const int form[][3] = {{-92, -2, 3}, {-70, -7, 6}, {-40, -17, 15}, {-5, -26, 25},
                                  {30, -28, 30}, {58, -22, 29}, {76, -12, 22}, {86, -2, 9}, {88, 3, 5}};
    Color back = 0x2a6a9c, side = 0x1d4e80, belly = 0x7fb2cc;
    double beat = sin(c * .05);
    for (int i = lround(-118 * s); i <= lround(88 * s); i++) {
        double u = i / s;
        double bend = u < 0 ? beat * u * u / 900 : 0;
        if (u < -86) {
            // Horizontal flukes seen edge-on, sweeping up and down.
            double t = (-u - 86) / 32;
            for (int v = lround(-9 * s * t); v <= lround(5 * s * t) + 1; v++)
                far_dot(x + d * i, y + lround(bend * s) + v - lround(8 * t * beat * s), back);
        }
        for (int k = 1; k < 9; k++) {
            const int *a = form[k - 1], *b = form[k];
            if (u < a[0] || u > b[0])
                continue;
            double t = (u - a[0]) / (b[0] - a[0]);
            int top = lround((mixd(a[1], b[1], t) + bend) * s);
            int bottom = lround((mixd(a[2], b[2], t) + bend) * s);
            for (int v = top; v <= bottom; v++) {
                Color q = v < top + 2 ? 0x5fa3c8 : v < bottom * .1 ? back : side;
                if (u > -30 && v > bottom * .42)
                    q = (v - top) % (int)fmax(2, 4 * s) ? belly : side;
                far_dot(x + d * i, y + v, q);
            }
            break;
        }
    }
    double flap = sin(c * .05 + 1);
    for (int j = 0; j < 30 * s; j++)
        for (int i = 0; i < (30 * s - j) * .5; i++)
            far_dot(x + d * lround(22 * s - j * .7 + i), y + lround(16 * s + j * (.55 + .4 * flap)), back);
    int ex = x + d * lround(66 * s), ey = y + lround(1 * s);
    int blink = (int)c % 110 < 5;
    for (int i = -2; i <= 2; i++)
        for (int j = -2; j <= 2; j++)
            if (abs(i) + abs(j) < 4)
                far_dot(ex + i, ey + j, blink ? side : abs(i) + abs(j) < 2 ? 0xffffff : 0x081a33);
    for (int i = 0; i < 20 * s; i++)
        far_dot(x + d * lround(84 * s - i), y + lround(8 * s + 3 * s * sin(i / (20 * s) * 2)), 0x0b2446);
    if (HOLIDAY) {
        // Somebody strung fairy lights from nose to tail.
        static const Color lights[] = {0xff3850, 0xffd23c, 0x3df08e, 0x5ac8ff};
        for (int i = 0; i < 19; i++) {
            double u = -74 + i * 8.6, sag = 5 * fabs(sin(i * .8));
            double top = u < -40 ? mixd(-7, -17, (u + 70) / 30) : u < -5 ? mixd(-17, -26, (u + 40) / 35)
                         : u < 30 ? mixd(-26, -28, (u + 5) / 35) : u < 58 ? mixd(-28, -22, (u - 30) / 28)
                                                                : mixd(-22, -4, (u - 58) / 26);
            double bend = u < 0 ? beat * u * u / 900 : 0;
            int lx = x + d * lround(u * s), ly = y + lround((top + bend + sag) * s);
            if ((unsigned)lx >= (unsigned)W || (unsigned)ly >= (unsigned)H || !*mask_px(opening, lx, ly))
                continue;
            int lit = ((int)c / 9 + i) % 4 != 0;
            if (lit)
                glow(lx, ly, 7, mix(0, lights[i % 4], .4));
            oval(lx, ly, 1, 1, lit ? lights[i % 4] : 0x33506e);
        }
    }
}

// Dolphins and penguins bend along the path they are actually swimming.
typedef Point (*Trail)(double t);
static void acrobat(Trail trail, double t, double pace, double size, double c) {
    int length = lround((HOLIDAY ? 25 : 46) * size);
    Color back = HOLIDAY ? 0x27304f : 0x4f8fc4, belly = HOLIDAY ? 0xffffff : 0xdff3ff;
    int hx = 0, hy = 0, hd = 1;
    for (int layer = 0; layer < 3; layer++)
        for (int k = length; k >= 0; k--) {
            Point a = trail(t - k * pace), b = trail(t - (k + 2) * pace);
            double dx = a.x - b.x, dy = a.y - b.y, n = fmax(.01, hypot(dx, dy));
            dx /= n;
            dy /= n;
            double f = (double)k / length;
            double wag = f * f * 4 * size * sin(c * .3 - f * 3);
            double r = HOLIDAY ? 6.2 * sqrt(fmax(0, sin((f * .92 + .07) * 3.1416)))
                               : f < .1 ? 1.6 : 7.2 * pow(sin(((f - .1) / .9 * .86 + .14) * 3.1416), .7);
            r *= size;
            double side = dx < 0 ? -1 : 1;
            double nx = -dy * side, ny = dx * side; // toward the belly
            double u = a.x + nx * wag, v = a.y + ny * wag;
            if (layer == 0) {
                oval(lround(u), lround(v), lround(r) + 1, lround(r) + 1, INK);
                if (!HOLIDAY && f > .38 && f < .52)
                    for (int j = 0; j < (f - .38) * 80 * size; j++)
                        dot(lround(u - nx * (r + j)), lround(v - ny * (r + j)), 0x3a72a6);
            } else if (layer == 1)
                oval(lround(u), lround(v), lround(r), lround(r), back);
            else if (f > .06 && f < .86)
                oval(lround(u + nx * r * .5), lround(v + ny * r * .5), lround(r * .5), lround(r * .5), belly);
            if (layer == 2 && k == length) {
                // Flukes or webbed feet.
                for (int j = -5; j <= 5; j++) {
                    int back_off = 2 + abs(j) / 2;
                    oval(lround(u - dx * back_off + nx * j * size), lround(v - dy * back_off + ny * j * size),
                         1, 1, HOLIDAY ? 0xff9a2e : back);
                }
            }
            if (layer == 2 && k == lround(length * (HOLIDAY ? .16 : .2))) {
                hx = lround(u);
                hy = lround(v);
                hd = dx < 0 ? -1 : 1;
            }
            if (layer == 2 && k == lround(length * .45))
                limb(u + nx * r * .3, v + ny * r * .3, u - dx * 8 * size + nx * (r + 3 + 2 * sin(c * .4)),
                     v - dy * 8 * size + ny * (r + 3 + 2 * sin(c * .4)), 1, HOLIDAY ? 0x3b4875 : 0x3a72a6);
            if (HOLIDAY && layer == 2 && k == 0) {
                oval(lround(a.x + dx * 2), lround(a.y + dy * 2), 2, 1, INK);
                oval(lround(a.x + dx * 2), lround(a.y + dy * 2), 1, 1, 0xff9a2e);
            }
        }
    box(hx - 1, hy - lround(2 * size) - 1, 3, 3, HOLIDAY ? 0xffffff : INK);
    dot(hx, hy - lround(2 * size), HOLIDAY ? INK : 0xffffff);
    if (HOLIDAY)
        draw_hat(hx - hd * 2, hy - lround(6 * size), hd, 4, c * .1);
}
