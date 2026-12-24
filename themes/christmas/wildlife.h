// A spotted porcupinefish with fluttering fins.
static void porcupine(int x, int y, double p, int variant) {
    static const Color pal[][8] = {
        // spine,    body,     back,     belly,    fin_dark, fin_lit,  cheek,    spot
        {0xffbc45, 0xff9623, 0xffd647, 0xfff4cf, 0xc45628, 0xffef92, 0xff6455, 0xba6331}, // golden amber
        {0xff94b2, 0xeb527c, 0xff9cb8, 0xffeef4, 0x9e2853, 0xffd6e3, 0xffb347, 0xb0305c}, // coral rose
        {0x7de8b2, 0x26b584, 0x7ef2be, 0xe8fff5, 0x137059, 0xc4ffea, 0xff8c6b, 0x168065}, // seafoam jade
        {0x8ec5ff, 0x3b86eb, 0x8cd0ff, 0xedf7ff, 0x1f4fa3, 0xd4efff, 0xff85a1, 0x245cb5}, // glacier blue
        {0xcda0ff, 0x8e56e3, 0xd4a8ff, 0xf7efff, 0x55299c, 0xebd9ff, 0xff87b8, 0x6234ad}, // plum violet
        {0xffb070, 0xf06535, 0xffaa6e, 0xfff2e0, 0xa8331e, 0xffdfb8, 0xff425c, 0xb84324}, // spiced tangerine
    };
    const Color *c = pal[(unsigned)variant % (sizeof pal / sizeof *pal)];
    int r = 9 + lround(sin(5 * p));
    for (int i = 0; i < 12; i++) {
        double a = i * tau / 12;
        for (int j = r; j <= r + 3; j++)
            box(x + lround(j * cos(a)), y + lround(j * sin(a)), 2, 2, c[0]);
    }
    oval(x, y, r + 1, r + 1, INK);
    oval(x, y, r, r, c[1]);
    oval(x, y - 2, r - 1, r - 3, c[2]);
    oval(x, y + 4, r - 2, r - 5, c[3]);
    for (int s = -1; s <= 1; s += 2) {
        int u = x + s * 4, v = y + lround(2 * sin(36 * p));
        oval(x + s * r, v, 4, 2, c[4]);
        oval(x + s * r, v - 1, 3, 1, c[5]);
        oval(u, y - 1, 2, 3, INK);
        dot(u, y - 2, 0xffffff);
        box(x + s * 6, y + 2, 2, 1, c[6]);
        box(x + s * 2, y - 6, 2, 2, c[7]);
    }
    oval(x, y + 3, 2, 2, c[1]);
    dot(x, y + 3, INK);
}

// Peppermint cleaner shrimp. The abdomen curls as the swimmerets paddle.
static void shrimp(int x, int y, double p, int variant) {
    static const Color pal[][6] = {
        // antenna,  legs,     tail,     stripe_w, stripe_r, rostrum
        {0xffedd2, 0xff9a79, 0xff4259, 0xfff4d5, 0xf0364b, 0xffad8b}, // peppermint red
        {0xffeef7, 0xffa6cf, 0xf24998, 0xfff7fb, 0xe03a86, 0xffb8db}, // candy pink
        {0xe0fff7, 0x7ef2d4, 0x1bc496, 0xf0fffb, 0x16ad84, 0x99fae0}, // mint stripe
        {0xfff6db, 0xffc76e, 0xf58420, 0xfffbe8, 0xe67217, 0xffd185}, // tangerine gold
        {0xe6f3ff, 0x8cc8ff, 0x3b86f2, 0xf2f8ff, 0x2f72d9, 0xa8d4ff}, // frost cobalt
        {0xf3e8ff, 0xc799ff, 0x9a4ff0, 0xfaf5ff, 0x843cd9, 0xd4b0ff}, // sugarplum
    };
    const Color *c = pal[(unsigned)variant % (sizeof pal / sizeof *pal)];
    for (int s = 0; s < 2; s++)
        for (int j = 0; j < 17; j++)
            dot(x - 7 - j, y - 3 - lround(j * (.32 + .38 * s) + 2 * sin(7 * p + j * .2)), c[0]);
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 8; j++)
            dot(x - 6 + i * 3 + lround(j * .45 * sin(24 * p + i)), y + j, c[1]);
    int v = y + lround(3 * sin(9 * p));
    oval(x + 13, v + 6, 4, 3, INK);
    oval(x + 13, v + 6, 3, 2, c[2]);
    for (int j = 5; j >= 0; j--) {
        int u = x - 4 + j * 3, b = y - 3 + j * j / 5 + (v - y) * j / 5;
        oval(u, b, 4, 4, INK);
        oval(u, b, 3, 3, j % 2 ? c[3] : c[4]);
    }
    oval(x - 7, y - 2, 7, 6, INK);
    oval(x - 7, y - 2, 6, 5, c[2]);
    box(x - 15, y, 7, 2, c[5]);
    oval(x - 9, y - 4, 3, 3, INK);
    dot(x - 10, y - 5, 0xffffff);
}

static int side_is_fish(int kind) {
    return kind == 0; // Porcupinefish face the glass.
}

static void side_swimmer(int x, int y, double p, int right, int variant, int kind) {
    if (kind == 2)
        jelly(x, y, (right ? 15 : 17) * p, variant);
    else if (kind == 1)
        shrimp(x, y, p, variant);
    else
        porcupine(x, y, p, variant);
}

// Curled fronds with amber tips and alternating leaflets.
static void fiddleheads(int x, int y, double p) {
    for (int i = -2; i <= 2; i++) {
        int length = 50 + 15 * cos(3.6 * i);
        int u = x;
        for (int j = 0; j < length; j++) {
            double t = (double)j / length;
            u = x + lround(t * (i * 10 + 4 * sin(3*p + t * 4)));
            box(u - 1, y - j, 3, 1, 0x076151);
            dot(u, y - j, 0x74d768);
            if (j % 6 == 0 && j < length - 5) {
                int side = j % 12 ? 1 : -1;
                for (int k = 1; k <= 6; k++)
                    box(u + side*k, y-j-k, 1, 3, k < 4 ? 0x25c772 : 0xa4ef59);
            }
        }
        for (int j = 0; j < 30; j++) {
            double a = .25*j, r = 6 - j*.17;
            int v = u + 6 - lround(r*cos(a));
            int b = y - length - lround(r*sin(a));
            box(v-1, b-1, 3, 3, j < 17 ? 0x7adc4a : 0xffb337);
            dot(v,b,0xffef90);
        }
    }
}

static void tube_sponges(int x, int y, double p) {
    for (int k = -2; k <= 2; k++) {
        int h = 22 + lround(10*cos(4*k+1));
        int u = x;
        for (int j = 0; j < h; j++) {
            u = x + 6*k + lround(j*.08*(k + sin(3*p + k)));
            box(u-5,y-j,11,1,0x482363);
            box(u-4,y-j,7,1,0x953fba);
            box(u-3,y-j,2,1,0xde81e2);
            if (j % 6 == 1)
                dot(u+1, y-j, 0x682674);
        }
        oval(u, y-h, 5, 3, 0xffb6cf);
        oval(u, y-h, 3, 2, 0x421b57);
    }
}

static void garden(double p) {
    if (W >= 620)
        thicket(140, W - 130, p, 1);
    eels(p);
    // Red feather fronds at the left, lime curls and round leaves at the right.
    grow(0, xedge_l(19), floor_y(235), 103, 3 * p, 1);
    grow(1, xedge_l(14), floor_y(249), 49, 2 * p, 0);
    grow(2, xedge_l(103), floor_y(237), 42, 4 * p, 0);
    sand_shadow(xedge_l(116), floor_y(249), 26, 6, .90);
    tube_sponges(xedge_l(116), floor_y(249), p);
    grow(3, xedge_r(464), floor_y(239), 94, 3 * p, 1);
    sand_shadow(xedge_r(449), floor_y(248), 24, 5, .88);
    fiddleheads(xedge_r(449), floor_y(248), p);
    grow(4, xedge_r(373), floor_y(239), 48, 3 * p, 1);
    if (W >= 620 && !clearing(W - W / 4 - 8)) {
        sand_shadow(W - W / 4 - 8, floor_y(249), 22, 5, .85);
        tube_sponges(W - W / 4 - 8, floor_y(249), p + 1.1);
    }
    // Small patches leave sand visible between them.
    static const int ref_grass[] = {9, 102, 143, 165, 315, 385, 465};
    int patches = W > 580 ? 7 + (W - 480) / 110 : 7;
    for (int i = 0; i < patches; i++) {
        int x = i < 7 ? (int)lround((double)ref_grass[i] * W / REF_W)
                      : (int)lround((0.24 + 0.52 * (i - 6) / (patches - 5)) * W);
        int y = floor_y(255) + (i*7)%12;
        for (int j = -10; j <= 10; j++) {
            int h = 4 + (j*j + i*3)%9;
            for (int k = 0; k < h; k++) {
                int u = x + j + lround(k*(j*.04 + .22*sin(5*p+i)));
                box(u, y-k, 2, 1, k < h/2 ? 0x0a675b : 0x4cc975);
                if (k == h-1)
                    dot(u,y-k,0xcaf78a);
            }
        }
    }
}
