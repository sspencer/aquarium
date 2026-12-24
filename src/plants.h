// Coin-shaped leaves on flexible stems.
static void pennywort(int x, int y, int height, double p) {
    for (int k = -1; k <= 1; k++) {
        int length = height - abs(k) * 13 + 4 * k;
        for (int j = 0; j < length; j++) {
            double t = (double)j / length;
            int u = x + lround(t * (7 * flow * t + k * 13 + 6 * sin(p + t * 4 + k)));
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
            int u = x + lround(t * (7 * flow * t + 11 * k + 7 * sin(p + 3 * t + k * .4)));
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
            int u = x + lround(t * (7 * flow * t + k * 10 + sin(p + k + 3 * t) * 4));
            int r = lround(5 * pow(sin(t * 3.14159), .8));
            box(u - r - 1, y - j, 2 * r + 3, 1, 0x092939);
            box(u - r, y - j, r, 1, 0x088e79);
            box(u, y - j, r, 1, 0x14545a);
            dot(u, y - j, 0x75e3a0);
        }
    }
}
enum { KELP, MILFOIL, SWORD, PENNYWORT, PLANTS };
static void plant(int kind, int x, int y, int h, double sway, int red) {
    if (kind == KELP)
        kelp(x, y, h, sway, red);
    else if (kind == MILFOIL)
        milfoil(x, y, h, sway);
    else if (kind == SWORD)
        sword(x, y, h < 64 ? h : 64, sway);
    else
        pennywort(x, y, h, sway);
}
// Rooted beside the walls. Each run draws its own kind and height for the spot.
static void grow(int spot, int x, int y, int h, double sway, int red) {
    int kind = vary(600 + spot, PLANTS);
    x += (int)vary(4000 + spot, 23) - 11;
    plant(kind, x, y, tall(spot, h), sway + vary(4100 + spot, 60) * .1, red);
}
// Fill the open floor of a wide tank with groves, taller toward the walls. Each run
// favors two kinds of plant and leaves its own patches of bare floor.
static void thicket(int left, int right, double p, int red) {
    int n = (right - left) / 24;
    for (int i = 0; i <= n; i++) {
        int x = left + i * (right - left) / (n > 0 ? n : 1) + vary(100 + i, 15) - 7;
        int y = floor_y(233) + i * 5 % 9;
        if (clearing(x) || !vary(200 + i, 6))
            continue;
        double edge = fabs(2. * x / W - 1), grove = fmax(0, sin(x * .024 + vary(1, 7)));
        int h = lround((24 + vary(300 + i, 34) + 24 * grove + 45 * edge * edge) * H / REF_H);
        int kind = (scene.flora + vary(400 + i, 2)) % PLANTS;
        plant(kind, x, y, kind == SWORD ? h * 2 / 3 : h, 3 * p + i * 1.7, red && i % 2);
    }
}
