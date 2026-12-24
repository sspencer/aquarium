// The stories. Each is one function run in three passes: CAST steers resident
// fish, BACK paints open water behind the scenery, FRONT paints the actors.
// Painting depends only on the frame, so any still can be drawn by itself.
#include "actors.h"
enum { CAST, BACK, FRONT };

typedef struct {
    int id, t;
    unsigned salt;
} Cue;
static struct {
    Cue cue;
    int on, wait, crew_n, crew[MAX_CREW];
} show = {.wait = 90};
static Cue playbill[FRAMES];

static const Color party[] = {0xff4a68, 0xffd84a, 0x4fe08a, 0x55c8ff, 0xff9ae0, 0xffffff};
static int stage_x(void) {
    return W * 58 / 100;
}
// Seat the crew in two rows on either side of the performer, all facing in.
static void audience(int t, double x, double y, int icon) {
    for (int k = 0; k < show.crew_n; k++) {
        int s = k % 2 ? 1 : -1;
        double u = fmax(28, fmin(W - 28, x + s * (62 + 32 * (k / 2))));
        summon(show.crew[k], u, y - 22 * (k / 2) + 3 * sin(t * .09 + k), 3.2);
        look_at(show.crew[k], x);
        if (icon && t % 90 == 14 * k)
            think(show.crew[k], icon, 60);
    }
}
static void crew_thinks(int icon, int life) {
    for (int k = 0; k < show.crew_n; k++)
        think(show.crew[k], icon, life);
}
static Color code_color(char c) {
    switch (c) {
    case 'r': return 0xff4a5e;
    case 'g': return 0x35d67c;
    case 'y': return 0xffdc4a;
    case 'w': return 0xf6fbff;
    case 'b': return 0x58c8ff;
    case 'p': return 0xff9ad0;
    case 'n': return 0xc47b45;
    default: return 0xff9b3d;
    }
}

// Dozens of tiny fish pour in from both sides and draw a picture together.
static void living_picture(int t, unsigned salt, int pass) {
    // clang-format off
    static const char *const calm[][13] = {
        {"  ppp   ppp  ", " prrrp prrrp ", "prrrrrprrrrrp", "prwrrrrrrrrrp", "prrrrrrrrrrrp",
         " prrrrrrrrrp ", "  prrrrrrrp  ", "   prrrrrp   ", "    prrrp    ", "     prp     ", "      p      ", NULL},
        {"    yyyyy    ", "  yy     yy  ", " y         y ", "y   b   b   y", "y   b   b   y",
         "y           y", "y  r     r  y", "y   rrrrr   y", " y         y ", "  yy     yy  ", "    yyyyy    ", NULL},
        {"      o      ", "     ooo     ", " o  oowooo   ", " oo owwwooo  ", " ooooowooobo ",
         " ooooowoooooo", " oo owwwooo  ", " o  oowooo   ", "     ooo     ", "      o      ", NULL}};
    static const char *const festive[][13] = {
        {"      y      ", "     yyy     ", "      g      ", "     ggg     ", "    grggg    ",
         "     ggg     ", "   gggygg    ", "  gbggggrgg  ", "    ggggg    ", "  ggygggbgg  ", " grggggggygg ", "      n      ", NULL},
        {"      w      ", "  w   w   w  ", "   w www w   ", "    w w w    ", " w   www   w ",
         "wwwwwwbwwwwww", " w   www   w ", "    w w w    ", "   w www w   ", "  w   w   w  ", "      w      ", NULL},
        {"  yy   yy    ", " y  y y  y   ", "  yyyryyy    ", "rrrrryrrrrr  ", "rrrrryrrrrr  ",
         "yyyyyyyyyyy  ", "rrrrryrrrrr  ", "rrrrryrrrrr  ", "rrrrryrrrrr  ", "rrrrryrrrrr  ", NULL}};
    // clang-format on
    const char *const *art = HOLIDAY ? festive[salt % 3] : calm[salt % 3];
    int cx = W / 2, top = lround(water_y(52)), i = 0;
    double sx = fmin(9, W / 15.), sy = fmin(8, water_h() / 24.);
    if (pass == CAST) {
        audience(t, cx, water_y(178), t > 230 && t < 420 ? STAR : 0);
        return;
    }
    if (pass != FRONT)
        return;
    if (t > 190 && t < 460)
        glow(cx, top + lround(5 * sy), lround(70 * ramp(t, 190, 250) * (1 - ramp(t, 420, 460))) + 1, 0x14323c);
    for (int j = 0; art[j]; j++)
        for (int k = 0; art[j][k]; k++) {
            if (art[j][k] == ' ')
                continue;
            i++;
            int s = i % 2 ? 1 : -1;
            double in = ramp(t, 10 + noise(i, 3) * 70, 150 + noise(i, 4) * 80);
            double out = ramp(t, 425 + noise(i, 5) * 40, 520 + noise(i, 6) * 40);
            double tx = cx + (k - 6) * sx, ty = top + j * sy + 2 * sin(t * .1 + k * .5);
            double fx = cx - s * (W / 2. + 30 + 60 * noise(i, 7)), fy = water_y(40 + 150 * noise(i, 8));
            double ex = cx + s * (W / 2. + 40), ey = water_y(30 + 160 * noise(i, 9));
            double loop = sin(in * 3.1416) * 46;
            double x = mixd(mixd(fx, tx, in), ex, out) + loop * sin(in * 6 + i);
            double y = mixd(mixd(fy, ty, in), ey, out) + loop * cos(in * 6 + i);
            minnow(lround(x), lround(y), in < 1 || out > 0 ? s : 1, code_color(art[j][k]), t + i * 3);
            if (in == 1 && out == 0 && (t + i * 29) % 97 < 5)
                sparkle(lround(x) + 2, lround(y) - 2, 2, 0xffffff);
        }
}

// A shark bothers a little school. The school becomes a much bigger fish.
static void bigger_fish(int t, unsigned salt, int pass) {
    (void)salt;
    static const char *const giant[] = {
        "      oooooo      oo", "    ooyoooooooo   oo", "  ooooyooyoooooo ooo", " oowwoyooyooyoooooo ",
        " oowwoyooyooyooooo  ", "ooooooyooyooyooooo  ", " oooooyooyooyoooooo ", "   oooyooyooooo  ooo",
        "    ooyoooooo     oo", "      oooo        oo", NULL};
    double wave = ramp(t, 0, 170), meet = W * .66, y = water_y(105);
    double arrive = ramp(t, 110, 270), flee = ramp(t, 398, 470);
    double shark_x = mixd(-125, meet - fmin(178, W * .42), arrive) - (W * .5 + 200) * flee;
    if (pass == CAST) {
        // Everyone else finds a corner until the danger is over.
        if (t > 120 && t < 430)
            for (int k = 0; k < show.crew_n; k++) {
                int s = puppets[show.crew[k]].on ? puppets[show.crew[k]].gx > W / 2. : k % 2;
                summon(show.crew[k], s ? W - 34 - 13 * (k / 2) : 34 + 13 * (k / 2), water_y(168 + 12 * (k % 3)), 4.8);
                look_at(show.crew[k], W / 2.);
            }
        if (t == 150)
            crew_thinks(ALERT, 50);
        if (t >= 430 && t < 560)
            audience(t, meet, water_y(60), HEART);
        return;
    }
    if (pass != FRONT)
        return;
    int shake = t > 372 && t < 398 ? (t % 4 < 2 ? -2 : 2) : 0;
    if (t > 110 && flee < 1) {
        Shark s = {lround(shark_x) + shake, lround(y + 5 * sin(t * .06)), t < 398 ? 1 : -1};
        draw_shark_styled(s, t * tau / (flee > 0 ? 300 : FRAMES), 1);
        if (HOLIDAY)
            draw_hat(s.x + s.d * 44, s.y - 14, s.d, 11, t * .1);
        if (t > 366)
            thought(s.x + s.d * 48, s.y - 22, ALERT, t - 366, 60);
        if (flee > 0)
            bubbles_from(s.x - s.d * 40, s.y, t, 9);
    }
    int i = 0;
    double chomp = t > 350 && t < 440 ? fmax(0, sin(t * .35)) : 0;
    double cheer = ramp(t, 470, 500), leave = ramp(t, 540, 640), form = ramp(t, 285, 350);
    double push = 34 * ramp(t, 352, 390);
    double scare = ramp(t, 222, 250) * (1 - form);
    for (int j = 0; giant[j]; j++)
        for (int k = 0; giant[j][k]; k++) {
            if (giant[j][k] == ' ')
                continue;
            i++;
            double a = tau * noise(i, 21), r = 46 * sqrt(noise(i, 22));
            double school_x = mixd(-70, meet, wave) + r * cos(a) * 1.3 + 4 * sin(t * .07 + i);
            double school_y = y + r * sin(a) * .7 + 3 * cos(t * .09 + i);
            double fly = scare * (46 + 50 * noise(i, 23));
            double jaw = j >= 5 && k < 5 ? chomp * (j - 4) * 2.4 : j < 5 && k < 5 ? -chomp * 2.5 : 0;
            double gx = meet + (k - 10) * 7.4 - push, gy = y + (j - 4.5) * 7.4 + jaw + 1.5 * sin(t * .15 + k * .4);
            gy += k > 15 ? 3 * sin(t * .25) : 0;
            double x = mixd(school_x + fly * cos(a) + fly * .7, gx, form), v = mixd(school_y + fly * sin(a), gy, form);
            x += leave * (W * .5 + 60 + 50 * noise(i, 24)) + 9 * sin(t * .3 + i) * cheer * (1 - leave);
            v += (14 * sin(a * 3) - 4 * fabs(sin(t * .2 + i))) * cheer;
            Color c = giant[j][k] == 'w' && form > .5 && leave == 0 ? (k == 4 && j == 4 ? 0x141a33 : 0xffffff)
                      : giant[j][k] == 'y' ? 0xffe27a : 0xff8a3c;
            minnow(lround(x), lround(v), form > .3 && t < 470 ? -1 : 1, c, t + i * 5);
        }
    if (HOLIDAY && form == 1 && cheer == 0)
        draw_hat(lround(meet - 33 - push), lround(y - 32 - chomp * 2), -1, 15, t * .1);
    if (t > 205 && t < 262)
        thought(lround(meet), lround(y - 40), ALERT, t - 205, 57);
    if (t > 480 && t < 560) {
        thought(lround(meet - 30), lround(y - 42), LAUGH, t - 480, 60);
        burst(lround(meet), lround(y), (t - 478) / 70., 46, 85, party, 6);
    }
}

// An octopus with too many arms finds the perfect hobby.
static void juggler(int t, unsigned salt, int pass) {
    static const Color skins[] = {0xf0629a, 0x9a6cf5, 0xff8650, 0x35b8c8};
    int x = stage_x(), ground = floor_y(236);
    if (pass == CAST) {
        if (t < 520)
            audience(t, x, water_y(140), t > 200 && t < 470 ? STAR : 0);
        if (t == 70)
            crew_thinks(HUH, 45);
        if (t == 440)
            crew_thinks(HEART, 60);
        return;
    }
    if (pass != FRONT)
        return;
    double in = ramp(t, 0, 95), gone = fmax(0, t - 512) / 42.;
    double ox = mixd(W + 45, x, in), oy = ground - 19 - 9 * fabs(sin(t * .13)) * (in < 1);
    oy -= gone * gone * (H + 60);
    double bow = ramp(t, 446, 462) - ramp(t, 484, 500);
    double open = ramp(t, 100, 130) * (1 - ramp(t, 436, 446)) + bow * .3;
    if (t > 95 && t < 500)
        spotlight(x, 0, ground + 12, 58, 0xffe7a8, .26 * ramp(t, 95, 130) * (1 - ramp(t, 470, 500)));
    if (gone > 0) {
        // A theatrical exit in a cloud of ink.
        for (int i = 0; i < 26; i++) {
            double a = tau * noise(i, 31), r = 30 * noise(i, 32) * fmin(1, gone * 2);
            int size = lround((9 + 5 * noise(i, 33)) * (1 - gone * .8));
            if (size > 0)
                oval(x + lround(r * cos(a)), ground - 20 + lround(r * sin(a) * .7), size, size, i % 2 ? 0x2a1c52 : 0x3b2a6b);
        }
    }
    if (oy < -50)
        return;
    sprite_haze = 0;
    Color skin = skins[salt % 4];
    if (t > 130 && t < 446)
        skin = mix(skin, skins[(salt + t / 80) % 4], ramp(t % 80, 0, 24));
    octopus(lround(ox), lround(oy + 6 * bow), t, skin, open, t % 83 < 5, in < 1 ? -1 : lround(sin(t * .14)));
    int items = t < 190 ? 2 : t < 250 ? 3 : t < 310 ? 5 : 7;
    for (int i = 0; i < items && t > 130 && gone == 0; i++) {
        double born = i < 2 ? 130 : i < 3 ? 190 : i < 5 ? 250 : 310;
        double q = fmod((t - 130) / 48. + (double)i / items, 1), swap = floor((t - 130) / 48. + (double)i / items);
        int s = fmod(swap, 2) ? -1 : 1;
        double u = x + s * mixd(-28, 28, q), v = ground - 38 - (34 + 3 * items) * 4 * q * (1 - q);
        double caught = ramp(t, 425, 442);
        u = mixd(u, x + (i - (items - 1) / 2.) * 9, caught);
        v = mixd(v, ground - 52 + 3 * bow - (i % 2) * 4, caught);
        double grow = ramp(t, born, born + 12);
        Color c = party[i % 5];
        int r = lround(4 * grow);
        oval(lround(u), lround(v), r + 1, r + 1, INK);
        if (HOLIDAY) {
            oval(lround(u), lround(v), r, r, c);
            box(lround(u) - 1, lround(v) - r - 2, 3, 2, 0xffd84a);
            box(lround(u) - r + 1, lround(v), 2 * r - 1, 1, 0xffffff);
        } else {
            oval(lround(u), lround(v), r, r, i % 2 ? 0xffc83c : 0xf0e8ff);
            box(lround(u) - 1, lround(v) - 1, 3, 3, i % 2 ? 0xfff0a0 : 0xffffff);
        }
        dot(lround(u) - 2, lround(v) - 2, 0xffffff);
    }
    if (t > 442 && t < 512)
        burst(x, ground - 50, (t - 442) / 65., 40, 70, party, 6);
}

// Somebody opens the lid. In the holiday tank, it's the cookie jar.
enum { CRUMBS = 16 };
static int bites[CRUMBS];
static Point crumb(int i, unsigned salt, int t) {
    int age = t - 30 - i * 12;
    double home = feast_x() + 34 * (noise(i, salt % 97) - .5);
    double drift = (W * .34) * (noise(i + 40, salt % 97) * 2 - 1) * ease(age / 210.);
    return (Point){fmax(20, fmin(W - 20, home + drift + 7 * sin(age * .06 + i))), 16 + age * (.72 + .2 * noise(i, 41)) * water_h() / 225.};
}
static void feast(int t, unsigned salt, int pass) {
    static const char *const cookie[] = {"  nn  ", " nknk ", "  nn  ", "nnwwnn", "  rr  ", "  nn  ", " n  n ", NULL};
    if (pass == CAST) {
        if (!t)
            for (int i = 0; i < CRUMBS; i++)
                bites[i] = 1 << 20;
        if (t == 24)
            crew_thinks(TREAT, 50);
        if (t < 36 || t > 420)
            return;
        for (int k = 0; k < show.crew_n; k++) {
            int f = show.crew[k], best = -1;
            double near = 1e9;
            for (int i = 0; i < CRUMBS; i++) {
                Point c = crumb(i, salt, t);
                // Prefer your own crumb, but nobody minds a detour.
                double d = range(f, c.x, c.y) + (i % show.crew_n == k ? 0 : 90);
                if (t > 34 + i * 12 && t < bites[i] && c.y < water_y(208) && d < near) {
                    near = d;
                    best = i;
                }
            }
            if (best < 0) {
                summon(f, feast_x() + (k - 2.5) * 34, water_y(62 + 12 * (k % 2)), 2.5);
                look_at(f, feast_x());
                continue;
            }
            Point c = crumb(best, salt, t);
            summon(f, c.x, c.y, 4.6);
            if (range(f, c.x, c.y) < 15 && puppets[f].on) {
                bites[best] = t;
                if (k == 0)
                    puppets[f].grow += .13;
                think(f, k ? TREAT : HEART, 26);
            }
        }
        if (t == 418 && show.crew_n)
            think(show.crew[0], LAUGH, 60);
        return;
    }
    if (pass != FRONT)
        return;
    double down = ramp(t, 0, 26) - ramp(t, 232, 262);
    if (down > 0) {
        int x = feast_x() + (t > 26 && t < 232 ? (t % 8 < 4 ? -1 : 1) : 0), y = lround(-24 + 26 * down);
        Color can = HOLIDAY ? 0xd8283f : 0x2f9fd8;
        box(x - 14, y - 12, 29, 25, INK);
        box(x - 13, y - 12, 27, 24, can);
        box(x - 13, y - 12, 4, 24, mix(can, 0xffffff, .4));
        box(x - 13, y - 4, 27, 9, 0xfff6dc);
        text(HOLIDAY ? "COOKIE" : "YUM", x, y - 2, 1, HOLIDAY ? 0xffd84a : 0xff8f4a);
        box(x - 11, y + 12, 23, 3, INK);
        box(x - 10, y + 12, 21, 2, 0xdce6ee);
    }
    for (int i = 0; i < CRUMBS; i++) {
        int age = t - 30 - i * 12;
        if (age < 0)
            continue;
        if (t >= bites[i]) {
            Point c = crumb(i, salt, bites[i]);
            static const Color bits[] = {0xffdc8a, 0xd98d4a, 0xfff4d0};
            burst(lround(c.x), lround(c.y), (t - bites[i]) / 20., 9, 14, bits, 3);
            continue;
        }
        Point c = crumb(i, salt, t);
        double gone = ramp(t, 440, 480);
        int x = lround(c.x), y = lround(fmin(c.y, floor_y(236 + i % 9)));
        if (noise(i, 77) < gone)
            continue;
        if (HOLIDAY && i % 2)
            paint(cookie, x, y, 1, 1);
        else {
            Color q = HOLIDAY ? (i % 4 ? 0xff5a70 : 0x58d68a) : i % 3 ? 0xff9b4a : 0xffd86a;
            box(x - 3, y - 2, 6, 5, INK);
            box(x - 2, y - 1, 4, 3, q);
            dot(x - 1, y - 1, 0xffffff);
        }
    }
}

// The hook comes down. The fish have been expecting it.
static void hook(int t, unsigned salt, int pass) {
    static const char *const boot[] = {"kkkkkk    ", "knnnNk    ", "knnnNk    ", "knnnNk    ", "knnnNkkkk ",
                                       "knnnnnnnnk", "knnnnnnnNk", "kNNNNNNNNk", "kkkkkkkkkk", NULL};
    static const char *const stocking[] = {"kkkkkkk   ", "kwwwwwk   ", "kwwwwwk   ", " krrrRk   ", " krrrRk   ", " krrrRkkk ",
                                           " krrrrrrrk", " kggrrrrRk", "  kggrrRRk", "   kkkkkk ", NULL};
    static const char *const worm[] = {" pp ", "pkkp", "pppp", " ppp", " pp ", "ppp ", " pp ", NULL};
    static const char *const cane[] = {" rww ", "w  rr", "r   w", "    w", "    r", "    r", "    w", "    w", "    r", NULL};
    int x = W * 42 / 100 + (int)(salt % 5) * 4, deep_y = lround(water_y(118));
    if (pass == CAST) {
        if (t > 430 && t < 560)
            audience(t, x, water_y(112), LAUGH);
        return;
    }
    if (pass != FRONT)
        return;
    double lower = ramp(t, 0, 90), yank = ramp(t, 372, 402);
    double line = lround(mixd(-20, deep_y, lower) - (deep_y + 40) * yank) + (t > 345 && t < 372 ? 3 * (t % 6 < 3) : 0);
    int tied = t > 338;
    if (yank < 1) {
        int sway = lround(3 * sin(t * .05));
        for (int j = 0; j < line; j++)
            dot(x + lround(sway * j / fmax(1, line)), j, 0xd8ecf4);
        int hx = x + sway;
        for (int layer = 1; layer >= 0; layer--)
            for (int j = 0; j < 14; j++) {
                double a = j * .28;
                oval(hx - 4 + lround(4 * cos(a)), lround(line) + 5 + lround(5 * sin(a)), layer, layer, layer ? INK : 0xe8f0f8);
            }
        box(hx, lround(line), 1, 6, 0xe8f0f8);
        if (tied)
            paint(HOLIDAY ? stocking : boot, hx - 2, lround(line) + 15, 1, 1.6);
        else
            paint(HOLIDAY ? cane : worm, hx - 7, lround(line) + 5 + (t / 6 % 2), 1, 1.3);
    }
    // Our hero looks it over, has a thought, pops out and comes back with a surprise.
    double look = ramp(t, 60, 150), off = ramp(t, 214, 262), back = ramp(t, 278, 332), bye = ramp(t, 560, 620);
    double fx = mixd(mixd(mixd(W + 30, x + 34, look), W + 45, off), x + 28, back) + (W + 60 - x) * bye;
    double fy = deep_y + 8 + 3 * sin(t * .1);
    double face = -1;
    if (off > 0 && back == 0)
        face = off < .12 ? mixd(-1, 1, off / .12) : 1;
    if (bye > 0)
        face = fmin(1, -1 + bye * 14);
    guest(0, lround(fx), lround(fy), face, 1.5, t);
    if (back > 0 && !tied)
        paint(HOLIDAY ? stocking : boot, lround(fx) - 24, lround(fy) + 8, 1, 1.6);
    thought(lround(fx) - 4, lround(fy) - 14, HUH, t - 128, 44);
    thought(lround(fx) - 4, lround(fy) - 14, IDEA, t - 176, 40);
    thought(lround(fx) - 4, lround(fy) - 14, LAUGH, t - 404, 70);
    if (t > 440 && t < 600) {
        // The angler sends back the only reasonable reply.
        double fall = (t - 440) / 150.;
        int px0 = x - 24 + lround(9 * sin(t * .06)), py0 = lround(mixd(-12, floor_y(238), fmin(1, fall)));
        veil_begin(px0 - 20, py0 - 34, 60, 50);
        if (HOLIDAY) {
            for (int s = -1; s <= 1; s += 2)
                limb(px0 + s * 5, py0 - 7, px0 + s * 11, py0 - 19, 0, 0xffffff);
            oval(px0, py0 - 21, 14, 7, INK);
            oval(px0, py0 - 21, 13, 6, 0xff4a5e);
            oval(px0, py0 - 21, 5, 6, 0xffffff);
            box(px0 - 15, py0 - 19, 31, 5, INK);
            paint(icons[PRESENT], px0, py0, 1, 1.8);
        } else {
            limb(px0, py0 - 10, px0, py0 - 4, 1, 0xf4f0dc);
            box(px0 - 1, py0 - 16, 27, 13, INK);
            box(px0, py0 - 15, 25, 11, 0xfff6dc);
            text("HA HA", px0 + 13, py0 - 12, 1, 0xff6a5a);
        }
        veil_end(ramp(t, 568, 598));
    }
}

// A visitor in a mask: souvenir photos on ordinary days, deliveries at Christmas.
static void visitor_diver(int t, unsigned salt, int pass) {
    double y = water_y(78), x = mixd(-50, W + 60, t / 620.);
    // Pause in the middle to work.
    double a = ramp(t, 0, 180), b = ramp(t, 440, 620);
    x = mixd(mixd(-50, W * .36, a), W + 60, b);
    y += 10 * sin(t * .02) - 16 * b;
    if (pass == CAST) {
        if (HOLIDAY) {
            if (t > 120 && t < 500)
                for (int k = 0; k < show.crew_n; k++) {
                    summon(show.crew[k], x - 58 - 22 * k + W * .3 * (x < W * .3), y + 26 + 14 * (k % 3), 3.6);
                    look_at(show.crew[k], x);
                    if (t % 100 == 30 + 11 * k)
                        think(show.crew[k], k % 2 ? HEART : PRESENT, 50);
                }
            return;
        }
        // Say cheese: line up in front of the lens.
        if (t > 90 && t < 420)
            for (int k = 0; k < show.crew_n; k++) {
                double u = fmin(W - 26, W * .36 + 82 + 34 * (k % 3));
                summon(show.crew[k], u, y + 24 * (k / 3) - 4 + 2 * sin(t * .1 + k), 3.4);
                look_at(show.crew[k], x);
            }
        if (t == 330)
            crew_thinks(LAUGH, 55);
        return;
    }
    if (pass != FRONT)
        return;
    int ix = lround(x), iy = lround(y);
    double wave = HOLIDAY ? .5 + .5 * sin(t * .2) * (t > 180 && t < 440) : .45;
    diver(ix, iy, 1, t, wave);
    if (HOLIDAY) {
        static const Color papers[] = {0xe83a52, 0x1fa36b, 0x4a86e8, 0xf0a52c, 0xa24bd0};
        if (t > 190 && t < 300)
            text("HO HO HO!", fmax(44, fmin(W - 44, ix + 26)), iy - 32 + lround(sin(t * .3)), 2, 0xffffff);
        for (int k = 0; k < 7; k++) {
            int birth = 190 + k * 38, age = t - birth;
            if (age < 0 || t > 640)
                continue;
            double fall = ease(age / 170.), px0 = W * (.13 + .12 * k + .03 * noise(k, salt % 91));
            int u = lround(mixd(ix - 10, px0, fmin(1, fall * 1.4)) + 6 * sin(age * .08) * (1 - fall));
            int v = lround(mixd(iy + 4, floor_y(236 + 9 * (k % 3)), fall));
            veil_begin(u - 22, v - 40, 44, 52);
            if (fall < 1) {
                Color c = party[k % 5];
                limb(u - 4, v - 8, u - 9, v - 19, 0, 0xffffff);
                limb(u + 4, v - 8, u + 9, v - 19, 0, 0xffffff);
                for (int i = -11; i <= 11; i++) {
                    int rise = lround(10 * sqrt(1 - i * i / 144.));
                    box(u + i, v - 19 - rise - 1, 1, rise + 2, INK);
                    box(u + i, v - 19 - rise, 1, rise, (i + 12) / 5 % 2 ? 0xffffff : c);
                }
            }
            gift(u, v, 12, papers[k % 5], k % 2 ? 0xffffff : 0xffdf56);
            veil_end(ramp(t, 560 + 8 * k, 590 + 8 * k));
        }
        return;
    }
    // The camera, three flashes, and the print.
    int cam_x = ix + 27, cam_y = iy - 2;
    box(cam_x - 6, cam_y - 5, 13, 11, INK);
    box(cam_x - 5, cam_y - 4, 11, 9, 0x5a6480);
    oval(cam_x + 3, cam_y + 1, 3, 3, INK);
    oval(cam_x + 3, cam_y + 1, 2, 2, 0x86f0ff);
    box(cam_x - 4, cam_y - 7, 4, 3, 0xffd84a);
    for (int k = 0; k < 3; k++) {
        int age = t - 230 - k * 45;
        if (age >= 0 && age < 10) {
            glow(cam_x + 4, cam_y - 4, 95 - 6 * age, mix(0xffffff, 0, age / 10.));
            sparkle(cam_x + 4, cam_y - 6, 9 - age, 0xffffff);
        }
    }
    if (t > 360 && t < 600) {
        int age = t - 360, u = lround(W * .36) + 34 + lround(8 * sin(age * .05)), v = lround(mixd(y, floor_y(214), ease(age / 190.)));
        veil_begin(u - 26, v - 22, 54, 46);
        box(u - 22, v - 18, 45, 37, INK);
        box(u - 21, v - 17, 43, 35, 0xfffaf0);
        box(u - 18, v - 14, 37, 24, 0x2391b5);
        double develop = ramp(age, 10, 90);
        guest(salt % 2 ? 4 : 0, u - 3, v - 3, 1, 1, 0);
        guest(1, u + 9, v - 1, -1, .7, 0);
        for (int j = -14; j < 10; j++)
            for (int i = -18; i < 19; i++)
                tint(u + i, v + j, 0x1a2c44, 1 - develop);
        heart(u, v + 14, .8);
        veil_end(ramp(age, 205, 238));
    }
}

// A mother whale and her calf sing their way past the city.
static void whale_song(int t, unsigned salt, int pass) {
    int d = salt % 2 ? 1 : -1;
    double s = fmin(1.05, fmax(.55, W / 480.)), q = t / 720.;
    double x = d > 0 ? mixd(-130 * s, W + 270 * s, q) : mixd(W + 130 * s, -270 * s, q);
    double y = water_y(92) + 9 * sin(t * .018), cx = x - d * 128 * s, cy = y + 30 * s + 10 * sin(t * .035 + 1);
    if (pass == CAST) {
        if (t > 150 && t < 560)
            for (int k = 0; k < show.crew_n; k++) {
                summon(show.crew[k], W * (.18 + .13 * k), water_y(150 + 14 * (k % 2)), 2.6);
                look_at(show.crew[k], x);
                if (t == 200 + 24 * k)
                    think(show.crew[k], ALERT, 60);
                if (t == 440 + 9 * k)
                    think(show.crew[k], HEART, 60);
            }
        return;
    }
    if (pass == BACK) {
        whale(lround(cx), lround(cy), d, s * .4, t * 1.6);
        whale(lround(x), lround(y), d, s, t);
        return;
    }
    for (int k = 0; k < 6; k++) {
        double age = fmod(t + k * 25, 150) / 150;
        int u = lround((k % 2 ? cx : x) + d * (k % 2 ? 34 : 84) * s + d * age * 34), v = lround((k % 2 ? cy : y) - 12 - age * 44 + 4 * sin(age * 12));
        if (age > .08 && age < .85 && t > 60)
            paint(icons[NOTE], u + 1, v + 1, 1, 1), box(u - 1, v - 3, 5, 1, k % 2 ? 0x9affd8 : 0xffe28a),
                box(u - 3, v + 2, 3, 2, k % 2 ? 0x9affd8 : 0xffe28a), box(u + 1, v + 1, 3, 2, k % 2 ? 0x9affd8 : 0xffe28a);
    }
}

// A little one is lost. The neighborhood sorts it out.
static void lost_and_found(int t, unsigned salt, int pass) {
    int k = salt % 2 ? 1 : 4, x = W * 46 / 100;
    double y = water_y(128), in = ramp(t, 0, 120), leave = ramp(t, 520, 640);
    double bx = mixd(-20, x, in) + 7 * sin(t * .045) * (t < 330), by = y + 5 * sin(t * .07);
    if (pass == CAST) {
        if (t > 190 && t < 330)
            for (int i = 0; i < show.crew_n && i < 3; i++) {
                summon(show.crew[i], bx + (i ? -44 - 26 * (i - 1) : 44), by - 20 * (i % 2), 3.2);
                look_at(show.crew[i], t > 285 ? W : bx);
            }
        if (t == 235 && show.crew_n)
            think(show.crew[0], HUH, 45);
        if (t == 290)
            crew_thinks(ALERT, 40);
        if (t == 440)
            crew_thinks(HEART, 60);
        return;
    }
    if (pass != FRONT)
        return;
    double rush = ramp(t, 296, 390), hug = ramp(t, 385, 400) - ramp(t, 500, 520);
    double px0 = mixd(W + 40, x + 38, rush), py0 = mixd(water_y(80), y - 4, rush) + 3 * sin(t * .08);
    // Two whole turns, easing in and out, so neither of them snaps into place.
    double spin = 2 * tau * ramp(t, 385, 520);
    if (t >= 385) {
        double ox = mixd(38, 26, hug), near = ramp(t, 385, 400);
        px0 = mixd(px0, x + 8 + ox * cos(spin), near);
        py0 = mixd(py0, y - 4 + 13 * sin(spin), near);
        bx = mixd(bx, x + 8 - (ox - 4) * cos(spin), near);
        by = mixd(by, y + 2 - 13 * sin(spin), near);
    }
    double go = leave * (W - x + 70);
    double pf = t < 385 ? -1 : hug > 0 && leave == 0 ? cos(spin) > 0 ? -1 : 1 : 1;
    double bf = t < 250 ? (sin(t * .045 + 1.57) > -.2 ? 1 : -1) : leave > 0 ? 1 : cos(spin) > 0 ? 1 : -1;
    guest(k, lround(px0 + go), lround(py0 - 10 * leave), leave > 0 ? 1 : pf, 1.65, t * 1.5);
    guest(k, lround(bx + go), lround(by), bf, .72, t * 2);
    int ix = lround(bx), iy = lround(by);
    if (t > 60 && t < 300) {
        // Tears are hard to see underwater, so they are drawn generously.
        for (int i = 0; i < 2; i++) {
            int age = (t + i * 13) % 26;
            box(ix + 5 + age / 5, iy + age / 2, 2, 3, 0xbdf2ff);
        }
        if (t < 185) {
            // Missing: one parent. Last seen being large.
            double open = ramp(t, 66, 78) * (1 - ramp(t, 175, 184));
            int r = lround(24 * open), u = ix, v = iy - 38;
            oval(ix + 3, iy - 12, 2, 2, 0xffffff);
            oval(u, v, r + 2, lround(18 * open) + 1, INK);
            oval(u, v, r + 1, lround(18 * open), 0xf4fbff);
            if (open > .9)
                guest(k, u, v + (k == 1 ? 0 : 1), 1, 1.15, t);
        } else
            thought(ix, iy - 8, SAD, t - 188, 44);
    }
    thought(ix, iy - 9, ALERT, t - 330, 44);
    if (t > 392 && t < 512) {
        int beat = t / 8 % 2;
        heart(x + 8, lround(y) - 44, 2.2 + .4 * beat);
        for (int i = 0; i < 5; i++) {
            double age = fmod(t + i * 21, 60) / 60;
            heart(x + 8 + lround(38 * sin(i * 2.5)), lround(y) - 14 - lround(40 * age), 1 - .5 * age);
        }
    }
}

// The tortoise and the hare, with gills.
static void big_race(int t, unsigned salt, int pass) {
    (void)salt;
    int start = 44, finish = W - 50;
    double lane_y = water_y(108), track = finish - start;
    if (pass == CAST) {
        if (t < 590)
            for (int k = 0; k < show.crew_n; k++) {
                summon(show.crew[k], W * (.2 + .125 * k), water_y(174 - 10 * (k % 2)), 3);
                look_at(show.crew[k], t < 110 ? start : t < 420 ? W * .6 : finish);
                if (t > 110 && t < 500 && t % 80 == 12 * k)
                    think(show.crew[k], t < 260 ? ALERT : STAR, 45);
            }
        return;
    }
    if (pass != FRONT)
        return;
    veil_begin(finish - 24, lround(lane_y) - 70, 60, 130);
    int top = lround(lane_y) - 52, bottom = lround(lane_y) + 46;
    for (int s = 0; s < 2; s++) {
        int x = finish - 5 + s * 26;
        limb(x, top, x, bottom, 1, HOLIDAY ? 0xffffff : 0xd8dfe8);
        for (int j = top; HOLIDAY && j < bottom; j++)
            if ((j + 60) / 5 % 2)
                box(x - 1, j, 3, 1, 0xff4058);
    }
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 9; i++)
            box(finish - 6 + i * 3, top + j * 3, 3, 3, (i + j) % 2 ? 0xffffff : INK);
    veil_end(1 - ramp(t, 0, 30) + ramp(t, 610, 640));
    text("FINISH", fmin(W - 26, finish + 8), top - 9, 1, 0xffe27a);
    if (t > 30 && t < 112)
        text(t < 56 ? "3" : t < 82 ? "2" : "1", W / 2, lround(water_y(60)), 4, 0xffe27a);
    else if (t >= 112 && t < 150)
        text("GO!", W / 2, lround(water_y(60)), 4, 0x7dffa0);
    // The favorite sprints, brags, and settles in for a nap.
    double hare_run = ramp(t, 112, 205), wake = ramp(t, 512, 560);
    double hx = mixd(mixd(-40, start, ramp(t, 0, 50)), start + track * .72, hare_run) + track * .24 * wake;
    double hy = lane_y - 26 + 3 * sin(t * .1) + (t > 270 && t < 505 ? 5 * sin(t * .03) : 0);
    double slow = fmin(1, fmax(0, (t - 112) / 382.));
    double tx = mixd(mixd(-60, start - 6, ramp(t, 0, 50)), finish + 4, slow), ty = lane_y + 20 + 3 * sin(t * .05);
    if (t > 520)
        ty -= 12 * fabs(sin((t - 520) * .12)) * (t < 600);
    double exit = ramp(t, 600, 660);
    guest(3, lround(hx + exit * 130), lround(hy), 1, 1.6, t > 230 && t < 505 ? t * .2 : t * 2);
    turtle(lround(tx + exit * 130), lround(ty), 1, t * tau / FRAMES);
    if (hare_run > 0 && hare_run < 1)
        for (int i = 0; i < 6; i++)
            box(lround(hx) - 34 - i * 7, lround(hy) - 9 + i * 7 % 18, 12, 1, 0xbdf2ff);
    thought(lround(hx) + 10, lround(hy) - 14, LAUGH, t - 215, 40);
    thought(lround(hx) + 10, lround(hy) - 14, SLEEPY, t - 268, 56);
    thought(lround(hx) + 10, lround(hy) - 14, ALERT, t - 508, 50);
    thought(lround(hx + exit * 130) + 10, lround(hy) - 14, SAD, t - 566, 50);
    if (t > 494) {
        burst(finish, lround(lane_y - 10), (t - 494) / 90., 70, 90, party, 6);
        static const char *const cup[] = {"kkkkkkkkk", "kyywyyyok", "k yywyyok", "kkyywyokk", "  kyyok  ", "   kok   ", "  kyyok  ", " kkkkkkk ", NULL};
        if (t > 520)
            paint(cup, lround(tx + exit * 130) + 22, lround(ty) - 25, 1, 1.5);
    }
}

// Five singers, five notes. Everyone knows this one.
static void concert(int t, unsigned salt, int pass) {
    static const signed char carol[][2] = {{2, 2}, {2, 2}, {2, 4}, {2, 2}, {2, 2}, {2, 4}, {2, 2}, {4, 2}, {0, 3}, {1, 1}, {2, 8},
                                           {3, 2}, {3, 2}, {3, 3}, {3, 1}, {3, 2}, {2, 2}, {2, 3}, {2, 1}, {2, 2}, {1, 2}, {1, 2}, {2, 2}, {1, 4}, {4, 4}, {-1, 0}};
    static const signed char ode[][2] = {{2, 2}, {2, 2}, {3, 2}, {4, 2}, {4, 2}, {3, 2}, {2, 2}, {1, 2}, {0, 2}, {0, 2}, {1, 2}, {2, 2}, {2, 3}, {1, 1}, {1, 4},
                                         {2, 2}, {2, 2}, {3, 2}, {4, 2}, {4, 2}, {3, 2}, {2, 2}, {1, 2}, {0, 2}, {0, 2}, {1, 2}, {2, 2}, {1, 3}, {0, 1}, {0, 4}, {-1, 0}};
    static const char *const words[] = {"JINGLE BELLS", "JINGLE BELLS", "JINGLE ALL THE WAY!", "OH WHAT FUN IT IS TO SWIM", "WITH FINS BEHIND A SLEIGH!"};
    static const int cast[] = {4, 3, 0, 5, 1};
    const signed char(*song)[2] = HOLIDAY ? carol : ode;
    int cx = W / 2, begin = 110, step = 6, beat = (t - begin) / step;
    double y = water_y(HOLIDAY ? 146 : 138), gap = fmin(46, W / 6.5);
    if (pass == CAST) {
        if (t > 60 && t < 560)
            for (int k = 0; k < show.crew_n; k++) {
                int s = k % 2 ? 1 : -1;
                summon(show.crew[k], fmax(26, fmin(W - 26, cx + s * (gap * 2.9 + 20 * (k / 2)))), y - 34 - 24 * (k / 2) + 4 * sin(t * .13), 3);
                look_at(show.crew[k], cx);
            }
        if (t == 510)
            crew_thinks(HEART, 70);
        return;
    }
    if (pass != FRONT)
        return;
    double lights = ramp(t, 60, 100) * (1 - ramp(t, 530, 560));
    if (lights > 0) {
        dim_tank(.28 * lights);
        for (int k = -1; k <= 1; k++)
            spotlight(cx + k * lround(gap * 1.6) + lround(9 * sin(t * .03 + k * 2)), 0, lround(y) + 44, 46, party[(k + 1 + t / 72) % 5], .24 * lights);
    }
    int at = 0, singer = -1, since = 0;
    for (int i = 0; song[i][0] >= 0; i++) {
        int length = song[i][1];
        if (beat >= at && beat < at + length && t >= begin) {
            singer = song[i][0];
            since = t - begin - at * step;
        }
        // Each note floats up from its singer, higher for higher pitches.
        int age = t - begin - at * step;
        if (age >= 0 && age < 66) {
            int u = cx + lround((song[i][0] - 2) * gap) + 12 + lround(4 * sin(age * .15)), v = lround(y) - 26 - song[i][0] * 5 - age;
            Color c = party[song[i][0]];
            if (age < 56 || age % 2) {
                box(u + 1, v - 7, 6, 3, INK), box(u + 1, v - 7, 3, 9, INK);
                oval(u, v + 2, 3, 2, INK);
                box(u + 2, v - 6, 4, 1, c), box(u + 2, v - 6, 1, 8, c);
                oval(u, v + 2, 2, 1, c);
            }
        }
        at += length;
    }
    double leave = ramp(t, 560, 640);
    for (int k = 0; k < 5; k++) {
        int s = k < 2 ? -1 : k > 2 ? 1 : salt % 2 ? 1 : -1;
        double in = ramp(t, 6 * k, 85 + 5 * k), home = cx + (k - 2) * gap;
        double x = mixd(home + s * (W / 2. + 60), home, in) + s * leave * (W / 2. + 60);
        double hop = k == singer && since < 10 ? 7 * sin(since * .314) : 0;
        double sway = in == 1 && leave == 0 ? sin(t * tau / (step * 8)) : 0;
        double face = in < 1 ? -s : leave > 0 ? s : k < 2 ? 1 : k > 2 ? -1 : (sway > 0 ? 1 : -1);
        int ix = lround(x + 3 * sway), iy = lround(y + 8 * fabs(k - 2.) * -.6 - hop);
        guest(cast[k], ix, iy, face, 1.35, k == singer ? t * 3 : t);
        if (HOLIDAY && in == 1 && leave == 0) {
            // Song sheets, held in no particular way.
            box(ix + (face > 0 ? 8 : -17), iy + 6, 10, 8, INK);
            box(ix + (face > 0 ? 9 : -16), iy + 7, 8, 6, 0xfff6dc);
            box(ix + (face > 0 ? 10 : -15), iy + 9, 5, 1, 0x8c98b3);
            box(ix + (face > 0 ? 10 : -15), iy + 11, 4, 1, 0x8c98b3);
        }
        if (k == singer && since < 14)
            sparkle(ix, iy - 20, 2, 0xffffff);
    }
    // The conductor.
    int podium = W * 62 / 100;
    box(podium - 13, floor_y(236), 27, 9, INK);
    box(podium - 12, floor_y(237), 25, 7, HOLIDAY ? 0x1c9a5c : 0x9c6234);
    box(podium - 12, floor_y(237), 25, 2, 0xffd84a);
    crablet(podium, floor_y(231), t, singer >= 0 ? .6 + .4 * sin(t * tau / (step * 4)) : .1, 0xff5340);
    if (HOLIDAY && singer >= 0) {
        int line = beat < 8 ? 0 : beat < 16 ? 1 : beat < 32 ? 2 : beat < 48 ? 3 : 4;
        int scale = text_width(words[line], 2) < W - 20 ? 2 : 1;
        text(words[line], cx, floor_y(255), scale, beat % 4 < 2 ? 0xffffff : 0xffe27a);
    }
    if (t > 505 && t < 600)
        burst(cx, lround(y) - 40, (t - 505) / 80., 60, 100, party, 6);
}

// Hello from a very small submarine with a very long banner.
static void parade_sub(int t, unsigned salt, int pass) {
    static const char *const hello[] = {"HELLO UP THERE!", "PLEASE DO NOT TAP THE GLASS", "SEAS THE DAY!", "WE CAN SEE YOU"};
    static const char *const merry[] = {"MERRY CHRISTMAS!", "PEACE ON EARTH AND SEA", "SANTA CLAWS IS COMING", "FLEECE NAVIDAD? FISH NAVIDAD!"};
    const char *words = HOLIDAY ? merry[salt % 4] : hello[salt % 4];
    int width = text_width(words, 2) + 16;
    double x = mixd(-60, W + 90 + width, t / 640.), y = water_y(84) + 8 * sin(t * .025);
    if (pass == CAST) {
        if (t > 90 && t < 560)
            for (int k = 0; k < show.crew_n; k++) {
                // Two outriders pace the bow, the rest escort the banner.
                double u = k < 2 ? x + 56 : x - 60 - 45 * (k - 2);
                if (u < 26 || u > W - 26)
                    continue;
                summon(show.crew[k], u, y + (k % 2 ? 34 : -30) + 4 * sin(t * .1 + k), 4.2);
                if (t % 120 == 17 * k)
                    think(show.crew[k], k % 2 ? HEART : STAR, 50);
            }
        return;
    }
    if (pass != FRONT)
        return;
    int ix = lround(x), iy = lround(y), tail = ix - 46;
    for (int i = 0; i < 12; i++)
        dot(tail + i, iy + lround(2 * sin(t * .15 + i * .3)), 0xe8f0f8);
    for (int i = 0; i < width; i++) {
        int u = tail - i, k = width - 1 - i, v = iy + lround(4 * sin(t * .09 - i * .045) * fmin(1, i / 30.));
        if ((unsigned)u >= (unsigned)W)
            continue;
        int notch = k < 8 ? 8 - k : 0;
        for (int j = -10; j <= 10; j++) {
            if (abs(j) < notch)
                continue;
            int edge = abs(j) == 10 || i == 0;
            Color cloth = HOLIDAY ? (abs(j) > 7 ? 0x1d9a5e : 0xfff8ea) : abs(j) > 7 ? 0x2f9fd8 : 0xfff8ea;
            dot(u, v + j, edge ? INK : cloth);
        }
        for (int j = 0; j < 5; j++)
            if (k >= 10 && text_bit(words, (k - 10) / 2, j))
                box(u, v - 5 + j * 2, 1, 2, HOLIDAY ? 0xd8283f : 0x274a7a);
    }
    submarine(ix, iy, 1, t);
}

// Two crabs, one plan. A sandcastle most of the year, a snowman in December.
static void builders(int t, unsigned salt, int pass) {
    int x = stage_x(), y = floor_y(243);
    if (pass == CAST) {
        if (t > 390 && t < 620)
            audience(t, x, water_y(150), HOLIDAY ? HEART : STAR);
        return;
    }
    if (pass != FRONT)
        return;
    enum { PIECES = 5 };
    double done[PIECES];
    for (int k = 0; k < PIECES; k++)
        done[k] = ramp(t, 78 + k * 62, 92 + k * 62);
    int finished = t > 350;
    veil_begin(x - 60, y - 96, 120, 100);
    if (HOLIDAY) {
        double wave = finished ? sin(t * .22) : 0, bob = finished ? lround(fabs(sin(t * .11)) * 2) : 0;
        int r[] = {19, 14, 11}, cy[] = {y - 15, y - 41, y - 61};
        for (int k = 0; k < 3; k++) {
            int q = lround(r[k] * done[k]), v = cy[k] - lround((1 - done[k]) * 14) - (k ? lround(bob) : 0);
            if (!q)
                continue;
            oval(x, v, q + 1, q, 0x2c4d78);
            oval(x, v, q, q - 1, 0xb7d3ea);
            oval(x - 2, v - 1, q - 3, q - 3, 0xe6f3fc);
            oval(x - 3, v - 3, q * 2 / 3, q * 2 / 3, 0xffffff);
        }
        int hy = cy[2] - lround(bob);
        if (done[3] > 0) {
            for (int s = -1; s <= 1; s += 2) {
                double up = s > 0 ? 13 + 9 * wave : 3;
                limb(x + s * 13, cy[1] - 2, x + s * 30, cy[1] - 4 - up, 1, 0x7a4a34);
                limb(x + s * 26, cy[1] - 3 - up * .8, x + s * 32, cy[1] - 1 - up, 0, 0x7a4a34);
            }
            for (int s = -1; s <= 1; s += 2)
                box(x + s * 4 - 1, hy - 4, 3, finished && t % 90 < 6 ? 1 : 4, INK);
            limb(x, hy + 1, x + 10, hy + 2, 1, 0xff8a2e);
            for (int i = -2; i <= 2; i++)
                box(x + i * 2 - 1, hy + 6 - abs(i), 2, 1, INK);
            for (int i = 0; i < 3; i++)
                box(x - 1, cy[1] - 7 + i * 7, 3, 3, INK);
        }
        if (done[4] > 0) {
            int drop = lround((1 - done[4]) * 20);
            box(x - 11, hy + 9, 23, 5, INK);
            box(x - 10, hy + 10, 21, 3, 0xe8304a);
            box(x + 5, hy + 12, 5, 12, INK);
            box(x + 6, hy + 12, 3, 11, 0xe8304a);
            box(x - 13, hy - 11 - drop, 27, 4, INK);
            box(x - 8, hy - 25 - drop, 17, 15, INK);
            box(x - 7, hy - 24 - drop, 5, 13, 0x4b5573);
            box(x - 8, hy - 14 - drop, 17, 3, 0xe8304a);
        }
        if (finished && t < 440)
            burst(x, y - 45, (t - 350) / 80., 50, 60, party, 6);
    } else {
        static const int part[][4] = {{0, 0, 74, 20}, {-28, 0, 20, 42}, {28, 0, 20, 42}, {0, 18, 28, 36}, {0, 54, 10, 12}};
        for (int k = 0; k < 5; k++) {
            int w = part[k][2], h = lround(part[k][3] * done[k]), u = x + part[k][0], v = y - part[k][1];
            if (!h)
                continue;
            box(u - w / 2 - 1, v - h - 1, w + 2, h + 2, 0x5a3a3a);
            box(u - w / 2, v - h, w, h, 0xe2b06a);
            box(u - w / 2, v - h, 3, h, 0xffdc9a);
            box(u + w / 2 - 4, v - h, 4, h, 0xb57f4c);
            if (k < 4)
                for (int i = 0; i < w; i += 8) {
                    box(u - w / 2 + i - 1, v - h - 5, 6, 6, 0x5a3a3a);
                    box(u - w / 2 + i, v - h - 4, 4, 5, 0xf2c680);
                }
            for (int i = 0; i < w * h / 60; i++)
                dot(u - w / 2 + (int)(noise(i, k) * w), v - (int)(noise(i, k + 9) * h), i % 2 ? 0xffe9b8 : 0xb57f4c);
        }
        if (done[3] > .9) {
            box(x - 7, y - 16, 15, 17, INK);
            oval(x, y - 16, 7, 6, INK);
            for (int s = -1; s <= 1; s += 2)
                oval(x + s * 28, y - 27, 3, 4, INK);
            oval(x, y - 39, 5, 5, INK);
        }
        if (done[4] > .9) {
            limb(x, y - 66, x, y - 84, 0, 0xf4f0dc);
            for (int i = 0; i < 15; i++)
                box(x + 1 + i, y - 84 + i / 3 + lround(1.5 * sin(t * .2 - i * .4)), 1, 9 - i * 2 / 3, 0xff4a5e);
        }
        if (finished) {
            // A tiny tenant tries every window.
            int spot = (t - 350) / 60 % 3, inside = (t - 350) % 60;
            double peek = ramp(inside, 4, 14) - ramp(inside, 46, 56);
            int u = x + (spot == 0 ? 0 : spot == 1 ? 28 : -28), v = spot ? y - 27 : y - 39;
            if (peek > 0) {
                oval(u, v, lround(4 * peek), lround(4 * peek), 0xffa53c);
                dot(u - 1, v - 1, INK), dot(u + 2, v - 1, INK);
                if (spot == 1)
                    thought(u + 4, v - 9, HEART, inside - 12, 36);
            }
            burst(x, y - 60, (t - 350) / 80., 50, 70, party, 6);
        }
    }
    // Finished work lasts as long as finished work ever does down here.
    veil_end(ramp(t, 610, 690));
    if (t > 600 && t < 700)
        for (int i = 0; i < 40; i++) {
            double age = (t - 600 - 40 * noise(i, 51)) / 60;
            if (age > 0 && age < 1)
                box(x + lround(80 * (noise(i, 52) - .5) + 24 * age * flow), y - lround(70 * noise(i, 53) - 20 * age), 2, 1, HOLIDAY ? 0xffffff : 0xf2c680);
        }
    for (int c = 0; c < 2; c++) {
        int s = c ? 1 : -1;
        double far = 54, pos = far, lift = finished && t < 600 ? .5 + .5 * sin(t * .3 + c * 3) : 0;
        int carrying = 0;
        for (int k = c; k < PIECES; k += 2) {
            double go = ramp(t, 34 + k * 62, 80 + k * 62), back = ramp(t, 96 + k * 62, 136 + k * 62);
            if (t > 30 + k * 62 && t < 140 + k * 62)
                pos = mixd(far, 34, go - back);
            if (t > 24 + k * 62 && t < 80 + k * 62)
                carrying = 1;
        }
        double in = ramp(t, 0 + 14 * c, 50 + 14 * c), out = ramp(t, 640, 720);
        int u = lround(x + s * (pos + (1 - in + out) * (W / 2. + 40))), v = y - 2 - (finished && t < 600 ? lround(3 * fabs(sin(t * .15 + c))) : 0);
        crablet(u, v, t + c * 9, carrying ? .9 : lift, (salt + c) % 2 ? 0xff5340 : 0xff9a2e);
        if (carrying) {
            oval(u, v - 17, 7, 5, INK);
            oval(u, v - 17, 6, 4, HOLIDAY ? 0xe6f3fc : 0xe2b06a);
            oval(u - 2, v - 18, 3, 2, 0xffffff);
        }
    }
}

// Rings to jump through, and three crabs with strong opinions.
static double hoop_dir, hoop_width;
static Point hoop_trail(double t) {
    double q = (t - 90) / 300;
    double x = -60 + q * (hoop_width + 120);
    return (Point){hoop_dir > 0 ? x : hoop_width - x, water_y(92) + water_y(38) * cos((x / hoop_width - .2) * tau / .6 * 1.0)};
}
static void hoops(int t, unsigned salt, int pass) {
    hoop_dir = salt % 2 ? 1 : -1;
    hoop_width = W;
    static const double spots[] = {.2, .5, .8};
    if (pass == CAST) {
        if (t > 40 && t < 480)
            for (int k = 0; k < show.crew_n; k++) {
                summon(show.crew[k], W * (.16 + .135 * k), water_y(182 - 12 * (k % 2)), 3);
                Point a = hoop_trail(t);
                look_at(show.crew[k], a.x);
                if (t == 230 + 20 * k || t == 400 + 7 * k)
                    think(show.crew[k], k % 2 ? STAR : HEART, 50);
            }
        return;
    }
    if (pass != FRONT)
        return;
    double fade = 1 - ramp(t, 14, 60) + ramp(t, 440, 490);
    int performers = HOLIDAY ? 3 : 2;
    for (int half = 0; half < 2; half++) {
        for (int k = 0; k < 3; k++) {
            int x = lround(W * spots[k]), y = lround(water_y(92) + water_y(38) * (k == 1 ? -1 : 1) + 2 * sin(t * .07 + k));
            for (int i = 0; i < 90; i++) {
                double a = tau * i / 90;
                if ((cos(a) > 0) != half || noise(i, k + 60) < fade)
                    continue;
                int u = x + lround(9 * cos(a)), v = y + lround(25 * sin(a));
                if (HOLIDAY) {
                    oval(u, v, 3, 3, 0x0a4a34);
                    oval(u, v, 2, 2, i % 3 ? 0x1fae62 : 0x64d67a);
                    if (i % 11 == 0)
                        oval(u, v, 1, 1, 0xff3f55);
                } else {
                    oval(u, v, 1 + i % 2, 1 + i % 2, 0x6fd8ec);
                    dot(u, v - 1, 0xffffff);
                }
            }
            if (HOLIDAY && half && fade <= 0) {
                paint((const char *const[]){"rr   rr", "rrr rrr", " rryrr ", "rrr rrr", "rr   rr", NULL}, x, y + 26, 1, 1.4);
            }
        }
        if (!half)
            for (int k = performers - 1; k >= 0; k--) {
                double lag = HOLIDAY ? 26 * k : 44 * k, size = HOLIDAY ? 1.15 : k ? .6 : 1.05;
                if (t - lag > 75 && t - lag < 420)
                    acrobat(hoop_trail, t - lag, (HOLIDAY ? .62 : .5) * REF_W / W * 1.1, size, t + 7 * k);
            }
    }
    for (int k = 0; k < 3; k++)
        for (int m = 0; m < performers; m++) {
            int order = hoop_dir > 0 ? k : 2 - k;
            double hit = 90 + 300 * (60 + W * spots[order]) / (W + 120.) + (HOLIDAY ? 26 : 44) * m;
            int x = lround(W * spots[k]), y = lround(water_y(92) + water_y(38) * (k == 1 ? -1 : 1));
            if (t > hit)
                burst(x, y, (t - hit) / 34, 18, 34, party, 6);
        }
    static const char *const scores[] = {"10", "9", "10"};
    double in = ramp(t, 0, 60) - ramp(t, 520, 570), cards = ramp(t, 425, 440) - ramp(t, 500, 515);
    for (int k = 0; k < 3; k++) {
        int x = stage_x() + (k - 1) * 40, y = lround(floor_y(240) + (1 - in) * 50);
        crablet(x, y, t + k * 7, cards > 0 ? cards : .15, k == 1 ? 0xff9a2e : 0xff5340);
        if (cards > .2) {
            box(x - 11, y - 34, 23, 17, INK);
            box(x - 10, y - 33, 21, 15, 0xfff8ea);
            text(scores[(k + salt) % 3], x + 1, y - 30, 2, 0xff5a4a);
        }
    }
}

// Somebody wonders what's on the other side of the glass. It's you.
static void nose_to_glass(int t, unsigned salt, int pass) {
    if (pass == CAST) {
        if (t > 300 && t < 400)
            audience(t, W / 2., water_y(70), LAUGH);
        return;
    }
    if (pass != FRONT)
        return;
    int s = salt % 2 ? 1 : -1, x0 = lround(W * (s > 0 ? .4 : .6)), y0 = lround(H * .5);
    double in = ramp(t, 0, 110), turn = ramp(t, 105, 130) - ramp(t, 350, 372), out = ramp(t, 365, 460);
    double x = mixd(-s * (W / 2. + 75) + W / 2., x0, in) + s * out * (W + 60. - (s > 0 ? x0 : W - x0));
    double y = y0 + 5 * sin(t * .06), close = 1 + .12 * (ramp(t, 215, 240) - ramp(t, 300, 325));
    const Color *c = palettes[0];
    double fit = fmin(1, H / 270.);
    if (turn < .5) {
        guest(0, lround(x), lround(y), s * (1 - 1.6 * turn), 5.2 * fit, t);
        return;
    }
    double wide = ease((turn - .5) * 2) * fit * close, tall = fit * close;
    int ix = lround(x), iy = lround(y);
    // Face to face: fins sculling, eyes roaming, lips against the glass.
    for (int side = -1; side <= 1; side += 2)
        for (int layer = 1; layer >= 0; layer--)
            for (int j = 0; j < 20; j++)
                oval(ix + side * lround((34 + j * .9) * wide), iy + lround((8 + (j - 6) * sin(t * .25) * .7) * tall),
                     3 + layer, lround((9 - j * .3) * tall) + layer, layer ? INK : j % 4 ? c[2] : c[3]);
    for (int j = 0; j < 22; j++)
        for (int i = -lround((5 + j * .8) * wide); i <= lround((5 + j * .8) * wide); i++)
            dot(ix + i, iy - lround((52 - j) * tall) + i * i / 40, j < 2 || (i + 60) % 7 == 0 ? c[1] : j < 6 ? c[3] : c[2]);
    int rx = lround(38 * wide), ry = lround(37 * tall);
    oval(ix, iy, rx + 2, ry + 2, INK);
    oval(ix, iy, rx, ry, c[1]);
    oval(ix, iy - 2, rx - 1, ry - 3, c[2]);
    oval(ix, iy - lround(12 * tall), lround(rx * .72), lround(ry * .55), c[3]);
    oval(ix, iy + lround(15 * tall), lround(rx * .62), lround(ry * .5), c[4]);
    int blink = (t > 150 && t < 157) || (t > 196 && t < 202) || (t > 322 && t < 329) || (t > 334 && t < 340);
    double gaze = t < 215 ? sin((t - 130) * .08) : 0;
    for (int side = -1; side <= 1; side += 2) {
        int ex = ix + side * lround(19 * wide), ey = iy - lround(7 * tall), er = lround(12 * tall), ew = lround(12 * wide);
        oval(ex, ey, ew + 1, er + 1, INK);
        oval(ex, ey, ew, er, blink ? c[2] : 0xffffff);
        if (blink)
            box(ex - ew + 2, ey, 2 * ew - 3, 2, INK);
        else {
            int lx = ex + lround(4 * gaze * wide - (t > 215 ? side * 2 : 0)), ly = ey + lround(2 * tall);
            oval(lx, ly, lround(6 * wide), lround(7 * tall), INK);
            oval(lx - 2, ly - 3, 2, 2, 0xffffff);
            dot(lx + 3, ly + 3, 0xa8c4e8);
        }
        oval(ix + side * lround(27 * wide), iy + lround(12 * tall), lround(5 * wide), 3, mix(c[3], 0xff5a7a, .5));
    }
    double kiss = ramp(t, 222, 240) - ramp(t, 298, 312);
    int mw = lround((7 + 5 * kiss) * wide), mh = lround((3 + 7 * kiss + 1.5 * sin(t * .2)) * tall), my = iy + lround(18 * tall);
    oval(ix, my, mw + 3, mh + 3, INK);
    oval(ix, my, mw + 2, mh + 2, mix(c[3], 0xff7a9a, .6));
    oval(ix, my, mw, mh, 0x5a1430);
    draw_hat(ix, iy - lround(34 * tall), s, lround(21 * wide), t * .1);
    if (kiss > .5 || (t > 300 && t < 372)) {
        // Fogged glass, and a finger-less attempt at a heart.
        double fog = t < 312 ? kiss : 1 - ramp(t, 335, 372);
        for (int j = -22; j <= 22; j++)
            for (int i = -26; i <= 26; i++) {
                double d = hypot(i / 26., j / 22.);
                if (d < 1)
                    tint(ix + i, my + j, 0xdff6ff, .42 * fog * (1 - d * d));
            }
        if (t > 256)
            heart(ix, my, 3 * fog);
    }
    if (t > 132 && t < 172)
        thought(ix + lround(30 * wide), iy - lround(34 * tall), HUH, t - 132, 40);
    bubbles_from(ix + lround(44 * wide), my, t, 4);
}

// Lights out. A bloom of glowing jellies drifts down like paper lanterns, then floats away.
static void lantern_night(int t, unsigned salt, int pass) {
    static const int festive[] = {2, 3, 4, 2, 3};
    if (pass == CAST) {
        if (t > 80 && t < 560)
            for (int k = 0; k < show.crew_n; k++) {
                summon(show.crew[k], W * (.2 + .12 * k), water_y(128 + 34 * (k % 2)) + 4 * sin(t * .05 + k), 1.8);
                look_at(show.crew[k], W / 2.);
                if (t == 170 + 60 * k)
                    think(show.crew[k], k % 2 ? HEART : STAR, 70);
            }
        return;
    }
    double dark = ramp(t, 0, 80) * (1 - ramp(t, 560, 650));
    if (pass != FRONT || dark <= 0)
        return;
    dim_tank(.5 * dark);
    int count = 9 + W / 60;
    for (int i = 0; i < 70; i++) {
        // Plankton that lights and fades while it drifts.
        double q = .5 + .5 * sin(t * .06 + i * 1.7);
        int x = (int)(noise(i, 81) * W + 9 * sin(t * .02 + i)), y = (int)(noise(i, 82) * water_h() - t * .12 + 90) % water_h();
        if (q * dark > .35)
            glow(x, y, 4, mix(0, HOLIDAY ? party[i % 4] : i % 3 ? 0x2a9ad8 : 0x4affc8, .8 * q * dark));
    }
    for (int i = 0; i < count; i++) {
        double rise = (t - 40 - 200 * noise(i, 83)) / (330 + 90 * noise(i, 84));
        if (rise <= 0 || rise >= 1)
            continue;
        int x = lround(W * (i + .5) / count + 12 * sin(t * .025 + i * 2)), y = lround(mixd(-40, water_y(70 + 120 * noise(i, 85)), sin(tau / 2 * rise)));
        int variant = HOLIDAY ? festive[i % 5] : (int)((i + salt) % 8);
        glow(x, y, 34, mix(0, HOLIDAY ? party[i % 3] : i % 2 ? 0x3aa8ff : 0xb05aff, .3));
        jelly(x - lround(drift_x), y, t * .1 + i, variant);
    }
}

// The seahorses' grand waltz. The couple dances it themselves (see residents.h);
// this only brings the crowd.
static void waltz(int t, unsigned salt, int pass) {
    if (pass != CAST || t < 300 || t > 540)
        return;
    Couple c = couple_at(0, 440, salt);
    audience(t, c.x, c.y + 8, t > 400 ? HEART : 0);
}

typedef struct {
    const char *name;
    int length;
    void (*play)(int t, unsigned salt, int pass);
} Story;
static const Story stories[] = {
    {"picture", 580, living_picture}, {"shark", 650, bigger_fish}, {"juggler", 570, juggler},
    {"feast", 490, feast},            {"hook", 625, hook},         {"diver", 650, visitor_diver},
    {"whale", 720, whale_song},       {"lost", 645, lost_and_found}, {"race", 665, big_race},
    {"concert", 645, concert},        {"parade", 640, parade_sub}, {"builders", 722, builders},
    {"hoops", 575, hoops},            {"glass", 465, nose_to_glass}, {"lanterns", 655, lantern_night},
    {"waltz", WALTZ, waltz},
};
enum { STORIES = sizeof stories / sizeof *stories };

static int find_story(const char *name) {
    for (int i = 0; name && i < STORIES; i++)
        if (!strcmp(stories[i].name, name))
            return i;
    return -1;
}
static void open_show(int id) {
    show.on = 1;
    show.cue = (Cue){id, 0, dice(1 << 20)};
    // A story outranks a game of tag.
    games[0].length = games[1].length = 0;
    show.crew_n = casting_call(show.crew, MAX_CREW, 1);
}
#ifdef LIVE
// The two scenes that need open water wait until no shark is due out there.
static int clashes(int id) {
    if (stories[id].play != bigger_fish && stories[id].play != whale_song)
        return 0;
    for (int e = event_frame; e < FRAMES && e < event_frame + stories[id].length; e += 15) {
        Shark s = patrol(e);
        if (s.d && s.x > -100 && s.x < W + 100)
            return 1;
    }
    return 0;
}
// Deal the stories like cards: no repeats until the whole deck has played. The
// waltz isn't in the deck. It comes around every few stories, by popular demand,
// and fills in when the only card left has to wait for a shark.
static int next_story(void) {
    static int deck[STORIES], left, last = -1, since_waltz;
    const int grand_waltz = STORIES - 1;
    int romance = current_population().pair && last != grand_waltz;
    if (!left)
        for (int i = 0; i < grand_waltz; i++)
            deck[left++] = i;
    int k = dice(left), tries = 0;
    while (tries < left && (deck[k] == last || clashes(deck[k]))) {
        k = (k + 1) % left;
        tries++;
    }
    if (romance && (since_waltz > 2 + dice(3) || tries == left)) {
        since_waltz = 0;
        return last = grand_waltz;
    }
    since_waltz++;
    last = deck[k];
    deck[k] = deck[--left];
    return last;
}
#endif

// Advance the director by one frame. hold keeps the next curtain down.
static void direct(int n, int hold) {
    now = n;
    playbill[n] = (Cue){-1, 0, 0};
    if (!show.on && !hold && --show.wait <= 0) {
        static int asked;
        int wanted = asked ? -1 : find_story(getenv("STORY"));
        asked = 1;
#ifdef LIVE
        open_show(wanted >= 0 ? wanted : next_story());
#else
        open_show(wanted >= 0 ? wanted : find_story(EXPORT_STORY));
#endif
    }
    if (show.on) {
        // Fish that have already left the tank are excused.
        int kept = 0;
        for (int k = 0; k < show.crew_n; k++)
            if (puppets[show.crew[k]].on || on_stage(show.crew[k]))
                show.crew[kept++] = show.crew[k];
        show.crew_n = kept;
        playbill[n] = show.cue;
        stories[show.cue.id].play(show.cue.t, show.cue.salt, CAST);
        if (++show.cue.t >= stories[show.cue.id].length) {
            show.on = 0;
            show.wait = 60 + dice(120);
#ifndef LIVE
            show.wait = 2 * FRAMES;
#endif
        }
    }
    tick_games(hold, show.on);
    move_puppets(n);
}
static void play_story(int n, int pass) {
    Cue c = playbill[n];
    if (c.id >= 0)
        stories[c.id].play(c.t, c.salt, pass);
}
static int waltz_time(int n) {
    Cue c = playbill[n];
    return c.id == STORIES - 1 ? c.t : -1;
}
static void backstage(void) {
    play_story(shot, BACK);
}
