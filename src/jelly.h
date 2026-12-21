// Bioluminescent jellyfish with 8 curated palettes (variant 0 is the classic amethyst).
static void jelly(int x, int y, double p, int variant) {
    static const Color pal[][7] = {
        // glow,     tent_odd, tent_even, bell_out, bell_in,  highlight, rim
        {0x371355, 0xf77dff, 0xa66cfa, 0x9551db, 0xff88ed, 0xffdeff, 0xff9ffd}, // amethyst purple
        {0x0e3b4e, 0x89f7ff, 0x34c6e8, 0x1ea8d4, 0x72f2ff, 0xdcffff, 0x8af6ff}, // bioluminescent cyan
        {0x4c172b, 0xff9bb0, 0xe85a7a, 0xe04868, 0xff8fa8, 0xffe3eb, 0xffa6ba}, // coral rose
        {0x0f3f36, 0x7bffd0, 0x2cc99e, 0x18b38a, 0x6dffcb, 0xdcffef, 0x84ffd6}, // seafoam emerald
        {0x4a280d, 0xffc966, 0xe88a35, 0xe37c24, 0xffc352, 0xfff2c2, 0xffd170}, // golden sea nettle
        {0x132258, 0x94beff, 0x527cf0, 0x3e66e8, 0x82b4ff, 0xdceaff, 0x98c4ff}, // electric sapphire
        {0x4a2016, 0xffaf85, 0xf07452, 0xeb6440, 0xffa77a, 0xffe9d6, 0xffb894}, // mandarin peach
        {0x24344c, 0xcce4ff, 0x8fb2d9, 0x7a9cc6, 0xc9e4ff, 0xf5fbff, 0xd6ecff}, // pearl opal
    };
    x += lround(drift_x);
    const Color *c = pal[(unsigned)variant % (sizeof pal / sizeof *pal)];
    glow(x, y, 25, c[0]);
    for (int k = -2; k <= 2; k++)
        for (int j = 0; j < 15 + 3 * sin(p + k); j++) {
            int u = x + 3 * k + 2 * sin(p + j * .37 + k);
            box(u - 1, y + j, 3, 2, INK);
            dot(u, y + j, k % 2 ? c[1] : c[2]);
        }
    int w = 11 + round(sin(p));
    oval(x, y - 3, w, 9, INK);
    oval(x, y - 3, w - 2, 7, c[3]);
    oval(x, y - 5, w - 4, 5, c[4]);
    box(x - 4, y - 9, 4, 2, c[5]);
    box(x - w, y, 2 * w + 1, 4, INK);
    box(x - w + 1, y + 1, 2 * w - 1, 2, c[6]);
    for (int i = -1; i <= 1; i += 2)
        box(x + i * 4, y - 5, 2, 4, INK);
}
