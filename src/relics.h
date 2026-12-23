// Sunken relics on the open floor. They are part of the still backdrop.
enum { STONE_DARK = 0x2b2849, STONE = 0x4a466e, STONE_LIT = 0x8284a8, MOSS = 0x2b9a7f };

static void moss(int x, int y, int w) {
    for (int i = -w; i <= w; i += 2)
        box(x + i, y, 2, 2 + pick(6), i % 4 ? 0x17635a : MOSS);
}

static void jar(int x, int y, int h, int lying) {
    for (int layer = 0; layer < 2; layer++)
        for (int j = 0; j < h; j++) {
            double t = (double)j / h;
            int r = t < .74 ? lround(3 + h * .23 * sin(tau / 2 * pow(t / .74, .8))) : t > .93 ? 5 : 3;
            for (int i = -r - !layer; i <= r + !layer; i++) {
                Color c = !layer                     ? INK
                          : t > .42 && t < .5        ? 0x3b2a4a
                          : i < -r / 3               ? 0xd98d5b
                          : i > r / 2                ? 0x7d3b36
                                                     : 0xb2603f;
                if (lying)
                    dot(x + j - h / 2, y - 8 + i, c);
                else
                    dot(x + i, y - j, c);
            }
        }
    if (!lying)
        for (int s = -1; s <= 1; s += 2)
            for (int j = 0; j < h / 4; j++)
                box(x + s * (4 + lround(4 * sin(tau / 2 * j * 4 / h))), y - h * 9 / 10 + j, 2, 1,
                    0x7d3b36);
}

static void amphorae(int x, int y) {
    jar(x - 14, y, 44, 0);
    jar(x + 7, y, 33, 0);
    jar(x + 22, y + 5, 36, 1);
}

// A weathered stone face, leaning where it settled.
static void idol_head(int x, int y) {
    for (int j = 0; j < 54; j++) {
        int u = x + (54 - j) / 7, v = y - 54 + j;
        int r = j < 6 ? 9 + j / 2 : j > 40 ? 11 + (j - 40) / 4 : 12;
        box(u - r - 1, v, 2 * r + 3, 1, INK);
        box(u - r, v, 2 * r + 1, 1, STONE);
        box(u - r, v, 2, 1, STONE_LIT);
        box(u + r / 2, v, r - r / 2 + 1, 1, STONE_DARK);
        if (j >= 15 && j < 19)
            box(u - 10, v, 20, 1, j < 17 ? STONE_LIT : STONE_DARK);
        if (j >= 19 && j < 24) {
            box(u - 8, v, 6, 1, INK);
            box(u + 4, v, 5, 1, INK);
        }
        if (j >= 19 && j < 34) {
            box(u - 1, v, 3 + (j - 19) / 6, 1, STONE_LIT);
            box(u + 2 + (j - 19) / 6, v, 2, 1, STONE_DARK);
        }
        if (j >= 39 && j < 42)
            box(u - 6, v, 12, 1, j == 40 ? INK : STONE_LIT);
    }
    moss(x + 7, y - 55, 9);
}

static void wreck(int x, int y) {
    for (int j = 0; j < 62; j++) {
        int u = x - 6 - j / 4;
        box(u - 2, y - 14 - j, 5, 1, INK);
        box(u - 1, y - 14 - j, 3, 1, 0x6e4636);
        dot(u - 1, y - 14 - j, 0xa87350);
        if (j == 46)
            for (int i = -17; i <= 17; i++) {
                box(u + i, y - 15 - j + i / 5, 1, 4, INK);
                box(u + i, y - 14 - j + i / 5, 1, 2, 0x8a5a41);
            }
    }
    for (int i = -44; i <= 44; i++) {
        int top = 12 + (i + 44) * (i + 44) / 175, keel = i > 8 ? (i - 8) * (i - 8) / 44 : 0;
        int rib = (i + 45) % 10 < 4;
        if (i < -8 && !rib)
            continue;
        // Planking has fallen away at the stern and leaves bare ribs.
        if (i < -8)
            top += 4 + (i * i) % 7;
        box(x + i, y - top - 1, 1, top - keel + 2, INK);
        for (int j = keel; j < top; j++)
            dot(x + i, y - j,
                i < -8                ? (i + 45) % 10 ? 0x6e4636 : 0xa87350
                : j > top - 4         ? 0xa87350
                : (j - keel) % 7 == 0 ? 0x2e1c2c
                                      : (j / 7 + i / 17) % 2 ? 0x6e4636 : 0x5c3830);
    }
    for (int i = 0; i < 3; i++)
        oval(x + 2 + i * 11, y - 13 - i * 4, 2, 2, INK);
    moss(x + 16, y - 24, 6);
}

static void drum(int x, int y, int h) {
    for (int i = -8; i <= 8; i++) {
        int top = h + (i * 7 + 60) % 5;
        box(x + i, y - top - 1, 1, top + 1, abs(i) == 8 ? INK : i % 4 == 0 ? STONE_DARK : STONE);
        if (i % 4 == 1 || i % 4 == -3)
            box(x + i, y - top, 1, top, STONE_LIT);
        dot(x + i, y - top - 1, INK);
    }
    box(x - 12, y - 6, 25, 7, INK);
    box(x - 11, y - 5, 23, 5, STONE);
    box(x - 11, y - 5, 23, 1, STONE_LIT);
}

static void columns(int x, int y) {
    drum(x - 20, y, 58);
    drum(x + 6, y, 25);
    moss(x + 6, y - 27, 6);
    for (int j = -7; j <= 7; j++) {
        box(x + 20, y - 5 + j, 25, 1, abs(j) == 7 ? INK : j % 4 ? STONE : STONE_DARK);
        if (j == -5 || j == -1)
            box(x + 21, y - 5 + j, 23, 1, STONE_LIT);
    }
    oval(x + 21, y - 5, 4, 7, INK);
    oval(x + 21, y - 5, 3, 6, STONE_LIT);
    oval(x + 21, y - 5, 1, 3, STONE);
}

static void anchor(int x, int y) {
    static const Color iron[] = {INK, 0x4d5b76, 0x93a7bd};
    for (int layer = 0; layer < 3; layer++) {
        int r = 3 - layer, shine = layer == 2;
        for (int j = 0; j < 52; j++)
            oval(x + j / 3 - shine, y - 8 - j, r, r, iron[layer]);
        for (int i = -13; i <= 13; i++)
            oval(x + 14 + i, y - 49 + i / 3 - shine, r, r, iron[layer]);
        for (int i = -24; i <= 24; i++)
            oval(x + i, y - 6 - i * i / 26 - i / 4 - shine, r, r, iron[layer]);
        for (int i = 0; i < 26; i++)
            oval(x + 18 + lround(5 * cos(i * .25)), y - 65 + lround(5 * sin(i * .25)), r - 1, r - 1,
                 iron[layer]);
    }
    for (int i = 0; i < 9; i++) {
        oval(x + 22 + i * 4 - i * i / 8, y - 58 + i * 7, 3, 3, INK);
        oval(x + 22 + i * 4 - i * i / 8, y - 58 + i * 7, 2, 2, 0x6c7b94);
        dot(x + 22 + i * 4 - i * i / 8, y - 58 + i * 7, INK);
    }
    moss(x + 14, y - 47, 8);
}

// A natural arch with a starfish resting on it.
static void rock_arch(int x, int y) {
    static const Color rock[] = {INK, STONE_DARK, STONE, STONE_LIT};
    for (int layer = 0; layer < 4; layer++)
        for (int i = 0; i <= 14; i++) {
            double a = tau / 2 * i / 14;
            int r = 9 + (i * 7) % 5 + (i < 3 || i > 11 ? 4 : 0);
            int u = x + lround(30 * cos(a)), v = y - 4 - lround(36 * sin(a));
            if (layer == 3)
                box(u - r / 2, v - r + 2, r * 2 / 3, 2, rock[layer]);
            else
                oval(u - 2 * (layer == 2), v - 2 * (layer == 2), r - 2 * layer + 1, r - 2 * layer + 1,
                     rock[layer]);
        }
    moss(x - 4, y - 49, 13);
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 7; j++)
            oval(x + 28 + lround(j * sin(tau * i / 5)), y - 18 - lround(j * cos(tau * i / 5)), j < 4,
                 j < 4, j < 4 ? 0xe8624a : 0xffb27a);
}

static void relics(int y) {
    static void (*const draw[])(int, int) = {amphorae, idol_head, wreck, columns, anchor, rock_arch};
    if (W < 620)
        return;
    for (int i = 0; i < 2; i++)
        if (scene.relic[i] > 0)
            draw[scene.kind[i]](site_x(scene.relic[i]), y);
}
