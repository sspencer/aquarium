// Shared stagecraft: timing curves, small painted sprites, lettering and the
// thought bubbles that let a wordless fish tell you what it is thinking.
static double ease(double t) {
    t = fmin(1, fmax(0, t));
    return t * t * (3 - 2 * t);
}
// Eased 0..1 progress between two frames of a scene.
static double ramp(double t, double from, double to) {
    return ease((t - from) / (to - from));
}
static double mixd(double a, double b, double t) {
    return a + (b - a) * t;
}
static Color mix(Color a, Color b, double t) {
    t = fmin(1, fmax(0, t));
    Color c = 0;
    for (int s = 0; s <= 16; s += 8)
        c |= (Color)lround(mixd((a >> s) & 255, (b >> s) & 255, t)) << s;
    return c;
}
// Repeatable noise. Scenes use it so that any frame can be drawn on its own.
static unsigned hash(unsigned a, unsigned b) {
    unsigned h = a * 374761393u + b * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
static double noise(unsigned a, unsigned b) {
    return (hash(a, b) & 0xffff) / 65536.;
}
static void tint(int x, int y, Color c, double amount) {
    if ((unsigned)x >= (unsigned)W || (unsigned)y >= (unsigned)H)
        return;
    unsigned char *p = px(screen, x, y);
    for (int k = 0; k < 3; k++)
        p[k] = lround(mixd(p[k], (c >> (16 - 8 * k)) & 255, amount));
}
static void add_light(int x, int y, Color c, double amount) {
    if ((unsigned)x >= (unsigned)W || (unsigned)y >= (unsigned)H || amount <= 0)
        return;
    unsigned char *p = px(screen, x, y);
    for (int k = 0; k < 3; k++)
        p[k] = fmin(255, p[k] + amount * ((c >> (16 - 8 * k)) & 255));
}
static void dim_tank(double amount) {
    size_t bytes = frame_bytes();
    int keep = lround(256 * (1 - amount));
    for (size_t i = 0; i < bytes; i += 3) {
        screen[i] = screen[i] * keep >> 8;
        screen[i + 1] = screen[i + 1] * keep >> 8;
        screen[i + 2] = (screen[i + 2] * keep + 40 * (256 - keep)) >> 8;
    }
}
// A thick tapered limb with an ink outline.
static void limb(double x0, double y0, double x1, double y1, int r, Color c) {
    int n = (int)fmax(fabs(x1 - x0), fabs(y1 - y0)) + 1;
    for (int layer = 1; layer >= 0; layer--)
        for (int i = 0; i <= n; i++)
            oval(lround(mixd(x0, x1, (double)i / n)), lround(mixd(y0, y1, (double)i / n)), r + layer,
                 r + layer, layer ? INK : c);
}
// Mirrored box: offsets grow in the facing direction.
static void hbox(int x, int d, int off, int y, int w, int h, Color c) {
    box(d > 0 ? x + off : x - off - w + 1, y, w, h, c);
}

static Color paint_color(char c) {
    switch (c) {
    case 'r': return 0xff3f55;
    case 'R': return 0xb01539;
    case 'w': return 0xffffff;
    case 'W': return 0xc4dcec;
    case 'y': return 0xffd84a;
    case 'o': return 0xff8f2e;
    case 'n': return 0xb5713d;
    case 'N': return 0x6d3b2c;
    case 'b': return 0x4cb8ff;
    case 'B': return 0x2459b8;
    case 'g': return 0x43cf6b;
    case 'G': return 0x0f7a4b;
    case 'p': return 0xff9ac4;
    case 's': return 0x8c98b3;
    case 'S': return 0x4b5573;
    default: return INK;
    }
}
// Paint a character sprite about its center. Facing left mirrors it.
static void paint(const char *const *rows, int x, int y, int d, double scale) {
    int w = 0, h = 0;
    for (; rows[h]; h++)
        w = fmax(w, strlen(rows[h]));
    int dw = lround(w * scale), dh = lround(h * scale);
    for (int j = 0; j < dh; j++) {
        const char *row = rows[(int)(j * h / dh)];
        int len = strlen(row);
        for (int i = 0; i < dw; i++) {
            int u = i * w / dw;
            if (u < len && row[u] != ' ')
                dot(d > 0 ? x - dw / 2 + i : x + dw / 2 - i, y - dh / 2 + j, paint_color(row[u]));
        }
    }
}

enum {
    NO_ICON, HEART, NOTE, ALERT, HUH, SLEEPY, STAR, SHARK_FIN, TREAT, LAUGH, IDEA, SAD,
    PRESENT, ICONS
};
// clang-format off
static const char *const icons[ICONS][12] = {
    [NO_ICON] = {NULL},
    [HEART] = {" rr rr ", "rwrrrrr", "rrrrrrr", " rrrrR ", "  rrR  ", "   R   ", NULL},
    [NOTE] = {"   kkkk", "   kkkk", "   k  k", "   k  k", " kkk kk", "kkk kkk", " k   k ", NULL},
    [ALERT] = {" rr ", " rr ", " rr ", " rr ", "    ", " rr ", " rr ", NULL},
    [HUH] = {" BBB ", "BB BB", "   BB", "  BB ", "  B  ", "     ", "  B  ", NULL},
    [SLEEPY] = {"BBBB   ", "  B    ", " B     ", "BBBB   ", "    BBB", "     B ", "    BBB", NULL},
    [STAR] = {"   y   ", "   y   ", "yyyyyyy", " yywyy ", "  yyy  ", " yy yy ", " o   o ", NULL},
    [SHARK_FIN] = {"     S  ", "    SS  ", "   SSS  ", "  SSSS  ", " SSSSSS ", "bbwbbwbb", " bb bb  ", NULL},
    [TREAT] = {"  nnn  ", " nNnnn ", "nnnnnNn", "nnNnnnn", "nnnnNnn", " nNnnn ", "  nnn  ", NULL},
    [LAUGH] = {"  yyyy  ", " yyyyyy ", "ykyyyyky", "kykyykyk", "yyyyyyyy", "ykkkkkky", " yrrrry ", "  yyyy  ", NULL},
    [IDEA] = {"  yyy  ", " ywyyy ", " ywyyy ", " yyyyy ", "  yyy  ", "  sss  ", "  SSS  ", NULL},
    [SAD] = {"  bbb  ", " bbbbb ", "bkbbbkb", "bbbbbbb", "bbkkkbb", " kbbbk ", "  bbb  ", NULL},
    [PRESENT] = {" yy yy ", "  yyy  ", "rrryrrr", "yyyyyyy", "rrryrrr", "rrryrrR", "rrryrRR", NULL},
};
// clang-format on

static void heart(int x, int y, double scale) {
    paint(icons[HEART], x, y, 1, scale);
}
// A comic bubble that springs open, lingers and closes.
static void thought(int x, int y, int icon, int age, int life) {
    if (!icon || age < 0 || age >= life)
        return;
    double open = fmin(1, fmin(age / 7., (life - age) / 5.));
    int up = y > 34 ? -1 : 1;
    int r = lround(8 * open);
    int cx = x < 14 ? 14 : x > W - 14 ? W - 14 : x;
    int cy = y + up * 14 + lround(sin(age * .12));
    oval(x, y + up * 3, 1, 1, INK);
    dot(x, y + up * 3, 0xffffff);
    oval(cx, cy, r + 2, r + 1, INK);
    oval(cx, cy, r + 1, r, 0xf4fbff);
    if (open > .8)
        paint(icons[icon], cx, cy, 1, 1);
}

// Three-by-five lettering, one octal digit per row.
static int text_bit(const char *s, int i, int j) {
    static const int letters[] = {025755, 065656, 034443, 065556, 074647, 074644, 034553,
                                  055755, 072227, 011152, 055655, 044447, 057755, 057775,
                                  025552, 065644, 025573, 065655, 034216, 072222, 055557,
                                  055552, 055775, 055255, 055222, 071247};
    static const int digits[] = {075557, 026227, 061247, 061216, 055711,
                                 074616, 034757, 071222, 075757, 075716};
    int k = i / 4, column = i % 4;
    if (i < 0 || k >= (int)strlen(s) || column == 3 || j < 0 || j > 4)
        return 0;
    char c = s[k];
    int bits = c >= 'A' && c <= 'Z' ? letters[c - 'A'] : c >= '0' && c <= '9' ? digits[c - '0']
               : c == '!' ? 022202 : c == '\'' ? 022000 : 0;
    return bits >> (3 * (4 - j) + 2 - column) & 1;
}
static int text_width(const char *s, int scale) {
    return ((int)strlen(s) * 4 - 1) * scale;
}
static void text(const char *s, int x, int y, int scale, Color c) {
    int w = text_width(s, scale);
    x -= w / 2;
    for (int layer = 0; layer < 2; layer++)
        for (int j = 0; j < 5; j++)
            for (int i = 0; i < w / scale; i++)
                if (text_bit(s, i, j)) {
                    if (layer)
                        box(x + i * scale, y + j * scale, scale, scale, c);
                    else
                        box(x + i * scale - 1, y + j * scale - 1, scale + 2, scale + 2, INK);
                }
}
static void sparkle(int x, int y, int r, Color c) {
    box(x - r, y, 2 * r + 1, 1, c);
    box(x, y - r, 1, 2 * r + 1, c);
    if (r > 1)
        oval(x, y, 1, 1, 0xffffff);
}
// Confetti, hearts or crumbs thrown from a point, slowed by the water.
static void burst(int x, int y, double age, int count, double reach, const Color *c, int colors) {
    if (age < 0 || age > 1)
        return;
    for (int i = 0; i < count; i++) {
        double a = tau * noise(i, 11), r = reach * (.35 + .65 * noise(i, 12)) * (1 - pow(1 - age, 3));
        int u = x + lround(r * cos(a)), v = y + lround(r * sin(a) + 14 * age * age);
        if (noise(i, 13) > age * .9)
            box(u, v, 1 + (i % 2), 1 + (i % 3 == 0), c[i % colors]);
    }
}
static void bubbles_from(int x, int y, int t, int count) {
    for (int i = 0; i < count; i++) {
        int age = (t + i * 47 / count) % 47;
        int r = 1 + i % 2;
        int u = x + lround(3 * sin(age * .22 + i * 2)), v = y - age;
        for (int k = 0; k < 8 * r; k++)
            tint(u + lround((r + 1) * cos(tau * k / (8 * r))), v + lround((r + 1) * sin(tau * k / (8 * r))), 0xb4f4f8, .85);
        dot(u - 1, v - 1, 0xffffff);
    }
}
// A soft beam falling from above onto the performers.
static void spotlight(int x, int top, int bottom, int half, Color c, double strength) {
    for (int y = top; y < bottom; y++) {
        double t = (double)(y - top) / (bottom - top), r = 5 + (half - 5) * t;
        for (int i = -(int)r; i <= (int)r; i++)
            add_light(x + i, y, c, strength * (1 - t * t) * (1 - abs(i) / (r + 1)));
    }
}
// Dissolve a scene prop: snapshot what is behind it, then let pixels show through.
static struct {
    unsigned char rgb[180 * 180 * 3];
    int x, y, w, h;
} veil;
static void veil_begin(int x, int y, int w, int h) {
    veil.x = x < 0 ? 0 : x;
    veil.y = y < 0 ? 0 : y;
    veil.w = fmax(0, fmin(180, fmin(W, x + w) - veil.x));
    veil.h = fmax(0, fmin(180, fmin(H, y + h) - veil.y));
    for (int j = 0; j < veil.h; j++)
        memcpy(veil.rgb + j * veil.w * 3, px(screen, veil.x, veil.y + j), veil.w * 3);
}
static void veil_end(double hidden) {
    if (hidden <= 0)
        return;
    for (int j = 0; j < veil.h; j++)
        for (int i = 0; i < veil.w; i++)
            if (noise(i, j + 500) < hidden)
                memcpy(px(screen, veil.x + i, veil.y + j), veil.rgb + (j * veil.w + i) * 3, 3);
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
// Water colors in dithered bands, like an old sixteen-bit sky.
static void gradient(const double *at, const Color *stops, int bands) {
    static const int bayer[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            double t = floor((double)y / H * bands + bayer[y & 3][x & 3] / 16.) / bands;
            t = fmin(1, t);
            int k = 0;
            while (t > at[k + 1])
                k++;
            dot(x, y, mix(stops[k], stops[k + 1], (t - at[k]) / (at[k + 1] - at[k])));
        }
}
