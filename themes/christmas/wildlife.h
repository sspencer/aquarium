// A spotted porcupinefish with fluttering fins.
static void porcupine(int x, int y, double p) {
    int r = 9 + lround(sin(5 * p));
    for (int i = 0; i < 12; i++) {
        double a = i * tau / 12;
        for (int j = r; j <= r + 3; j++)
            box(x + lround(j * cos(a)), y + lround(j * sin(a)), 2, 2, 0xffbc45);
    }
    oval(x, y, r + 1, r + 1, INK);
    oval(x, y, r, r, 0xff9623);
    oval(x, y - 2, r - 1, r - 3, 0xffd647);
    oval(x, y + 4, r - 2, r - 5, 0xfff4cf);
    for (int s = -1; s <= 1; s += 2) {
        int u = x + s * 4, v = y + lround(2 * sin(36 * p));
        oval(x + s * r, v, 4, 2, 0xc45628);
        oval(x + s * r, v - 1, 3, 1, 0xffef92);
        oval(u, y - 1, 2, 3, INK);
        dot(u, y - 2, 0xffffff);
        box(x + s * 6, y + 2, 2, 1, 0xff6455);
        box(x + s * 2, y - 6, 2, 2, 0xba6331);
    }
    oval(x, y + 3, 2, 2, 0xf17242);
    dot(x, y + 3, INK);
}

// Peppermint cleaner shrimp. The abdomen curls as the swimmerets paddle.
static void shrimp(int x, int y, double p) {
    for (int s = 0; s < 2; s++)
        for (int j = 0; j < 17; j++)
            dot(x - 7 - j, y - 3 - lround(j * (.32 + .38 * s) + 2 * sin(7*p + j*.2)),
                0xffedd2);
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 8; j++)
            dot(x - 6 + i * 3 + lround(j * .45 * sin(24*p + i)), y + j, 0xff9a79);
    int v = y + lround(3 * sin(9 * p));
    oval(x + 13, v + 6, 4, 3, INK);
    oval(x + 13, v + 6, 3, 2, 0xff4259);
    for (int j = 5; j >= 0; j--) {
        int u = x - 4 + j * 3, b = y - 3 + j*j/5 + (v-y)*j/5;
        oval(u, b, 4, 4, INK);
        oval(u, b, 3, 3, j % 2 ? 0xfff4d5 : 0xf0364b);
    }
    oval(x - 7, y - 2, 7, 6, INK);
    oval(x - 7, y - 2, 6, 5, 0xff4653);
    box(x - 15, y, 7, 2, 0xffad8b);
    oval(x - 9, y - 4, 3, 3, INK);
    dot(x - 10, y - 5, 0xffffff);
}

static void side_swimmer(int x, int y, double p, int right) {
    if (right)
        shrimp(x, y, p);
    else
        porcupine(x, y, p);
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
    // Red feather fronds at the left, lime curls and round leaves at the right.
    milfoil(xedge_l(19), floor_y(235), 103, 3*p);
    sword(xedge_l(14), floor_y(249), 49, 2*p);
    kelp(xedge_l(103), floor_y(237), 42, 4*p, 0);
    sand_shadow(xedge_l(116), floor_y(249), 26, 6, .90);
    tube_sponges(xedge_l(116), floor_y(249), p);
    pennywort(xedge_r(464), floor_y(239), 94, 3*p);
    sand_shadow(xedge_r(449), floor_y(248), 24, 5, .88);
    fiddleheads(xedge_r(449), floor_y(248), p);
    kelp(xedge_r(373), floor_y(239), 48, 3*p, 1);
    if (W >= 620) {
        kelp(W / 4 + 8, floor_y(244), 46, 3 * p + .6, 1);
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
