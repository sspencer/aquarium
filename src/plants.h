// Coin-shaped leaves on flexible stems.
static void pennywort(int x, int y, int height, double p) {
    for (int k = -1; k <= 1; k++) {
        int length = height - abs(k) * 13 + 4 * k;
        for (int j = 0; j < length; j++) {
            double t = (double)j / length;
            int u = x + lround(t * (k * 13 + 6 * sin(p + t * 4 + k)));
            box(u - 1, y - j, 3, 1, 0x093535);
            dot(u, y - j, 0x80b749);
            if ((j + 3 * k) % 10 || j < 5)
                continue;
            int r = j > length - 12 ? 4 : 6;
            int a = u + ((j + 3 * k) % 20 ? 1 : -1) * r;
            oval(a, y - j, r + 1, 5, 0x092e34);
            oval(a, y - j, r, 4, 0x24895c);
            oval(a, y - j - 1, r - 1, 3, 0x91c947);
            box(a - 2, y - j - 3, 3, 1, 0xe4f981);
            dot(a, y - j, 0x456a37);
        }
    }
}
// Fine, alternating leaflets on bronze-red stems.
static void milfoil(int x, int y, int height, double p) {
    for (int k = -2; k <= 2; k++) {
        int h = height - abs(k) * 11;
        for (int j = 0; j < h; j++) {
            double t = (double)j / h;
            int u = x + lround(t * (11 * k + 7 * sin(p + 3 * t + k * .4)));
            box(u - 1, y - j, 3, 1, 0x632244);
            dot(u, y - j, 0xfc915b);
            if (j % 4)
                continue;
            for (int s = -1; s <= 1; s += 2) {
                int length = 3 + lround(5 * sin(t * tau / 2));
                for (int a = 1; a <= length; a++) {
                    int v = y - j - a * a / 11 - (s + 1) / 2;
                    box(u + s * a, v, 1, 2, 0xc1365a);
                    dot(u + s * a, v, a == length ? 0xffcd78 : 0xff6b66);
                }
            }
        }
    }
}
// Broad lance-shaped leaves, each with a pale central vein.
static void sword(int x, int y, int h, double p) {
    for (int k = -3; k <= 3; k++) {
        int length = h - abs(k) * h / 6;
        for (int j = 0; j < length; j++) {
            double t = (double)j / length;
            int u = x + lround(t * (k * 10 + sin(p + k + 3 * t) * 4));
            int r = lround(5 * pow(sin(t * 3.14159), .8));
            box(u - r - 1, y - j, 2 * r + 3, 1, 0x092939);
            box(u - r, y - j, r, 1, 0x088e79);
            box(u, y - j, r, 1, 0x14545a);
            dot(u, y - j, 0x75e3a0);
        }
    }
}
static void garden(double p) {
    kelp(9, 250, 116, 3 * p, 0);
    milfoil(40, 240, 92, 3 * p + .2);
    pennywort(67, 244, 65, 2 * p);
    sword(99, 254, 48, 3 * p);
    kelp(126, 248, 30, 4 * p, 0);
    pennywort(458, 247, 110, 3 * p + 2);
    kelp(431, 248, 97, 3 * p + 1, 0);
    milfoil(393, 250, 58, 4 * p);
    sword(453, 254, 56, 2 * p + 1);
    sword(26, 257, 41, 3 * p + 2);
    // Low carpet in the cracks along the stone floor.
    for (int i = 0; i < 16; i++) {
        int x = 132 + i * 14, y = 264 - abs(240 - x) / 21;
        for (int j = -5; j <= 5; j++) {
            int h = 4 + (i * 31 + j * j) % 8 + 3 * sin(i * 1.7);
            int u = x + 2 * j + lround(2 * sin(4 * p + i + .4 * j));
            oval(u, y - h / 2, 2, 1 + h / 2, 0x0a5645);
            box(u - 1, y - h, 2, 3, 0x49af61);
            dot(u, y - h, 0xb2d95d);
        }
    }
}
