// Hidden flounder buried in the seabed: only its raised periscope eyes
// occasionally pop up from the sand, look around, blink, and disappear again.
typedef struct {
    int state;   // 0=hidden, 1=rising, 2=peeking, 3=ducking
    int timer;
    int spot;
    int look_x, look_y, gaze_timer, blink_timer;
    double lift;
} Flounder;

static Flounder flounder;

static void flounder_dot(int x, int y, int floor_clip, Color c) {
    if (y <= floor_clip)
        dot(x, y, c);
}

static void flounder_box(int x, int y, int w, int h, int floor_clip, Color c) {
    for (int j = y; j < y + h; j++)
        if (j <= floor_clip)
            for (int i = x; i < x + w; i++)
                dot(i, j, c);
}

static void draw_flounder_eyes(int x, int y, double lift, int lx, int ly, int blink, Color dark,
                               Color mid, Color lit) {
    if (lift <= 0.01)
        return;
    double e = lift * lift * (3.0 - 2.0 * lift);
    int rise = (int)lround(e * 8.0);
    int mw = 7 + (int)lround(e * 4.0);
    int mh = 1 + (int)lround(e * 2.0);
    // Subtle disturbed sand/silt ridge where the flounder is buried.
    oval(x, y + 1, mw, mh, dark);
    oval(x, y, mw - 1, mh > 1 ? mh - 1 : 1, mid);
    for (int i = -mw + 2; i <= mw - 2; i += 3)
        dot(x + i, y - (mh > 1 ? 1 : 0), lit);

    // Tiny puff of displaced sand grains while popping up or ducking back down.
    if (lift > 0.06 && lift < 0.65) {
        int spread = (int)lround(lift * 12.0);
        int hop = (int)lround(sin(lift * 4.8) * 4.0);
        dot(x - 6 - spread / 2, y - 1 - hop, lit);
        dot(x + 7 + spread / 2, y - 2 - hop / 2, mid);
        dot(x - 2 - spread / 3, y - 3 - hop, mid);
        dot(x + 3 + spread / 3, y - 2 - hop, lit);
    }

    // Two close-set periscope eyes emerging above the seabed line.
    int ey = y + 3 - rise;
    for (int s = -1; s <= 1; s += 2) {
        int ex = x + s * 4;
        flounder_box(ex - 3, ey - 2, 7, 5, y, INK);
        flounder_box(ex - 2, ey - 3, 5, 7, y, INK);
        flounder_box(ex - 2, ey - 2, 5, 5, y, mid);
        if (!blink) {
            flounder_box(ex - 2, ey - 1, 5, 3, y, 0xfffce8);
            flounder_box(ex - 1, ey - 2, 3, 5, y, 0xfffce8);
            flounder_box(ex - 1, ey - 2, 3, 1, y, 0xffffff);
            flounder_box(ex - 2, ey - 2, 5, 1, y, dark);
            int px = ex - 1 + lx;
            int py = ey - 1 + ly;
            if (px < ex - 2)
                px = ex - 2;
            if (px > ex + 1)
                px = ex + 1;
            if (py < ey - 1)
                py = ey - 1;
            if (py > ey + 1)
                py = ey + 1;
            flounder_box(px, py, 2, 2, y, INK);
            flounder_dot(px + (lx < 0 ? 0 : 1), py, y, 0xffffff);
        } else {
            flounder_box(ex - 2, ey - 1, 5, 3, y, mid);
            flounder_box(ex - 1, ey - 2, 3, 1, y, lit);
            flounder_box(ex - 2, ey, 5, 1, y, INK);
        }
    }
}

#ifdef LIVE
static void flounder_pick_gaze(void) {
    static const int dirs[][2] = {{-1, 0}, {1, 0}, {0, -1}, {-1, -1}, {1, -1}, {0, 0}};
    int k;
    do {
        k = pick(6);
    } while (dirs[k][0] == flounder.look_x && dirs[k][1] == flounder.look_y);
    flounder.look_x = dirs[k][0];
    flounder.look_y = dirs[k][1];
    flounder.gaze_timer = 28 + pick(44);
}

static void init_flounder(void) {
    flounder.state = 0;
    flounder.timer = 30 * (5 + pick(10));
    flounder.spot = pick(3);
    flounder.lift = 0.0;
    flounder.look_x = 0;
    flounder.look_y = -1;
    flounder.gaze_timer = 30;
    flounder.blink_timer = 0;
}

static void tick_flounder(int panic) {
    const int rise_ticks = 16, duck_ticks = 14;
    if (panic) {
        if (flounder.state != 0) {
            flounder.lift -= 0.14;
            if (flounder.lift <= 0.0) {
                flounder.lift = 0.0;
                flounder.state = 0;
                flounder.timer = 30 * (8 + pick(15));
            }
        }
        return;
    }
    if (flounder.timer > 0)
        flounder.timer--;
    switch (flounder.state) {
    case 0: // hidden under the sand
        flounder.lift = 0.0;
        if (flounder.timer <= 0) {
            flounder.state = 1;
            flounder.timer = rise_ticks;
            flounder.blink_timer = 0;
            flounder_pick_gaze();
        }
        break;
    case 1: // popping up
        flounder.lift = 1.0 - (double)flounder.timer / rise_ticks;
        if (flounder.timer <= 0) {
            flounder.lift = 1.0;
            flounder.state = 2;
            flounder.timer = 30 * (5 + pick(5));
        }
        break;
    case 2: // looking around
        flounder.lift = 1.0;
        if (flounder.blink_timer > 0)
            flounder.blink_timer--;
        if (--flounder.gaze_timer <= 0) {
            flounder_pick_gaze();
            if (pick(3) == 0)
                flounder.blink_timer = 5;
        }
        if (flounder.timer <= 0) {
            flounder.state = 3;
            flounder.timer = duck_ticks;
        }
        break;
    case 3: // ducking back into the sand
        flounder.lift = (double)flounder.timer / duck_ticks;
        if (flounder.timer <= 0) {
            flounder.lift = 0.0;
            flounder.state = 0;
            flounder.spot = pick(3);
            flounder.timer = 30 * (12 + pick(24));
        }
        break;
    }
}
#endif

static void render_flounder(int n, int x, int y, Color dark, Color mid, Color lit) {
#ifdef LIVE
    (void)n;
    draw_flounder_eyes(x, y, flounder.lift, flounder.look_x, flounder.look_y,
                       flounder.blink_timer > 0, dark, mid, lit);
#else
    // Deterministic brief peek in the 900-frame video/still export.
    if (n < 260 || n > 460)
        return;
    double lift = 1.0;
    if (n < 278)
        lift = (n - 260) / 18.0;
    else if (n > 444)
        lift = (460 - n) / 16.0;
    int lx = n < 315 ? -1 : n < 355 ? 0 : n < 405 ? 1 : -1;
    int ly = n >= 315 && n < 355 ? -1 : 0;
    int blink = (n >= 362 && n <= 366) || (n >= 418 && n <= 422);
    draw_flounder_eyes(x, y, lift, lx, ly, blink, dark, mid, lit);
#endif
}
