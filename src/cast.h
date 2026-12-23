// Direction for the resident fish. A scene or a game claims a fish and gives it
// a mark to hit; when nobody claims it any longer it swims home to its own route.
// Live mode holds that route still meanwhile, so no visitor changes species on camera.
typedef struct {
    int on, claimed, look, icon, icon_age, icon_life;
    double x, y, vx, vy, gx, gy, speed, face, weight, grow, home_speed;
} Puppet;
static Puppet puppets[COUNT];

#ifdef LIVE
enum { SOLO_BASE = LIVE_IND_BASE };
#else
enum { SOLO_BASE = SCHOOL + 3 };
#endif
enum { MAX_CREW = 6 };

// Separate dice keep the directors from disturbing the visitors' own shuffle.
static unsigned dice_state = 20241;
static int dice(unsigned limit) {
    dice_state = dice_state * 1664525u + 1013904223u;
    return (dice_state >> 8) % limit;
}
static int now;

static int on_stage(int i) {
#ifdef LIVE
    if (!active_slot[i])
        return 0;
#endif
    Point a = puppets[i].on ? (Point){puppets[i].x, puppets[i].y} : paths[now][i].pos;
    return a.x > 24 && a.x < W - 24;
}
static void summon(int i, double x, double y, double speed) {
    Puppet *q = &puppets[i];
    if (!q->on) {
        const Swimmer *s = &paths[now][i];
        const Swimmer *before = &paths[(now + FRAMES - 1) % FRAMES][i];
        *q = (Puppet){.on = 1, .x = s->pos.x, .y = s->pos.y};
        q->face = natural_face(s->route, tau * now / FRAMES);
        q->vx = fmax(-9, fmin(9, s->pos.x - before->pos.x));
        q->vy = fmax(-4, fmin(4, s->pos.y - before->pos.y));
        // move_puppets still takes this frame's step, so start one step back.
        q->x -= q->vx;
        q->y -= q->vy;
    }
    q->claimed = 1;
    q->look = 0;
    q->home_speed = 0;
    q->gx = x;
    q->gy = fmax(water_y(24), fmin(water_y(206), y));
    q->speed = speed;
}
static void look_at(int i, double x) {
    puppets[i].look = x < puppets[i].x ? -1 : 1;
}
static void think(int i, int icon, int life) {
    Puppet *q = &puppets[i];
    q->icon = icon;
    q->icon_age = 0;
    q->icon_life = life;
}
static double range(int i, double x, double y) {
    return hypot(puppets[i].x - x, puppets[i].y - y);
}

static void move_puppets(int n) {
    for (int i = 0; i < COUNT; i++) {
        Puppet *q = &puppets[i];
        Swimmer *s = &paths[n][i];
        s->pose = (Pose){0};
        if (!q->on)
            continue;
        double natural = natural_face(s->route, tau * n / FRAMES), want;
        if (q->claimed) {
            double dx = q->gx - q->x, dy = q->gy - q->y, d = hypot(dx, dy);
            double v = fmin(q->speed, d * .11), n1 = d > .01 ? v / d : 0;
            q->vx += .15 * (dx * n1 - q->vx);
            q->vy += .15 * (dy * n1 - q->vy);
            q->x += q->vx;
            q->y += q->vy;
            q->weight = fmin(1, q->weight + .035);
            want = q->look && fabs(q->vx) < 1.2 ? q->look : fabs(q->vx) > .3 ? (q->vx < 0 ? -1 : 1)
                                                         : q->look ? q->look : (q->face < 0 ? -1 : 1);
        } else {
            double ox = q->x - s->pos.x, oy = q->y - s->pos.y, d = hypot(ox, oy);
            q->home_speed = fmin(2.8, q->home_speed + .09);
            double keep = d > .01 ? fmax(0, 1 - fmin(q->home_speed, .6 + d * .06) / d) : 0;
            double x = s->pos.x + ox * keep, y = s->pos.y + oy * keep;
            y = q->y + fmax(-5, fmin(5, y - q->y));
            q->vx = x - q->x;
            q->vy = y - q->y;
            q->x = x;
            q->y = y;
            q->weight = fmax(0, q->weight - .025);
            q->grow *= .97;
            want = d > 14 && fabs(q->vx) > .3 ? (q->vx < 0 ? -1 : 1) : natural;
        }
        q->face += fmax(-.14, fmin(.14, want - q->face));
        if (!q->claimed && q->weight == 0 && hypot(q->x - s->pos.x, q->y - s->pos.y) < 1.5 &&
            fabs(q->face - natural) < .1) {
            q->on = 0;
            continue;
        }
        s->pos = (Point){q->x, q->y};
        s->depth = mixd(s->depth, .24 + .01 * (i % 5), ease(q->weight));
        s->pose = (Pose){1, q->icon, q->icon_age, q->icon_life, q->face, q->vx, q->vy, q->grow};
        if (q->icon && ++q->icon_age >= q->icon_life)
            q->icon = NO_ICON;
        q->claimed = 0;
    }
}

// Small unscripted-looking games between whichever fish happen to be nearby.
enum { TAG, CHAT, CONGA, DANCE, NAP, SNOOP, GAMES };
typedef struct {
    int kind, t, length, n, wait;
    unsigned salt;
    int who[MAX_CREW];
    double x, y;
} Game;
static Game games[2] = {{.wait = 30}, {.wait = 170}};
static const int topics[][4] = {
    {SHARK_FIN, ALERT, SHARK_FIN, LAUGH}, {NOTE, NOTE, NOTE, HEART}, {HUH, TREAT, HUH, IDEA},
    {SLEEPY, HUH, SLEEPY, LAUGH},         {PRESENT, HUH, PRESENT, HEART}, {HEART, ALERT, HEART, HEART},
    {IDEA, HUH, SHARK_FIN, SAD},          {STAR, HUH, STAR, STAR}};

static int playing(int i) {
    for (int g = 0; g < 2; g++)
        for (int k = 0; games[g].length && k < games[g].n; k++)
            if (games[g].who[k] == i)
                return 1;
    return 0;
}
// Gather up to want fish. The first is random, the rest are its neighbors.
// Stories may recruit anyone in view; games take only the idle, and always
// leave a third of the tank free to come and go.
static int casting_call(int *who, int want, int anyone) {
    int pool[INDIVIDUALS], n = 0, visible = 0, busy = 0;
    for (int i = SOLO_BASE; i < SOLO_BASE + INDIVIDUALS; i++) {
        if (!on_stage(i))
            continue;
        visible++;
        busy += puppets[i].on;
        if (anyone || (!puppets[i].on && !playing(i)))
            pool[n++] = i;
    }
    if (!anyone && want > visible * 2 / 3 - busy)
        want = visible * 2 / 3 - busy;
    if (!n || want <= 0)
        return 0;
    int first = dice(n), count = 0;
    double x = paths[now][pool[first]].pos.x, y = paths[now][pool[first]].pos.y;
    while (count < want && n) {
        int best = count ? 0 : first;
        for (int k = 1; count && k < n; k++) {
            Point a = paths[now][pool[k]].pos, b = paths[now][pool[best]].pos;
            if (hypot(a.x - x, a.y - y) < hypot(b.x - x, b.y - y))
                best = k;
        }
        who[count++] = pool[best];
        pool[best] = pool[--n];
    }
    return count;
}

static void start_game(Game *g) {
    static const int lengths[GAMES] = {390, 250, 450, 280, 330, 250};
    static const int players[GAMES] = {2, 2, MAX_CREW, 2, 1, 1};
    static int last = -1;
    int kind = dice(GAMES);
    if (kind == last)
        kind = (kind + 1) % GAMES;
#ifndef LIVE
    // The exported loop has to close with everybody back on their own route.
    if (now + lengths[kind] > FRAMES - 250 || now < 12)
        return;
#endif
    int n = casting_call(g->who, players[kind], 0);
    if (!n)
        return;
    if (n < players[kind] && kind != CONGA)
        kind = SNOOP;
    if (kind == CONGA && n < 3)
        kind = n == 2 ? DANCE : NAP;
    if (n > players[kind])
        n = players[kind];
    last = kind;
    double x = 0, y = 0;
    for (int k = 0; k < n; k++) {
        x += paths[now][g->who[k]].pos.x / n;
        y += paths[now][g->who[k]].pos.y / n;
    }
    double side = fmin(80, W / 4);
    g->kind = kind;
    g->t = 0;
    g->length = lengths[kind];
    g->n = n;
    g->salt = dice(1 << 20);
    g->x = fmax(side, fmin(W - side, x));
    g->y = fmax(water_y(60), fmin(water_y(160), y));
}

static void play_game(Game *g) {
    int t = g->t, a = g->who[0], b = g->who[g->n > 1], turn = g->salt % 2 ? 1 : -1;
    switch (g->kind) {
    case TAG: {
        // Halfway through, the chaser catches up and the roles flip.
        int it = t < 210 ? b : a, runner = t < 210 ? a : b;
        double q = t * .042 + g->salt % 7, reach = fmin(150, W * .3);
        double x = W / 2. + (g->x - W / 2.) * .4 + reach * sin(q), y = water_y(105) + water_y(48) * sin(q * 1.7);
        summon(runner, x, y, 4.4);
        double back = puppets[runner].vx < 0 ? 1 : -1;
        double gap = t > 180 && t < 212 ? 12 : 34;
        summon(it, puppets[runner].x + back * gap, puppets[runner].y, 4.6);
        if (t == 12)
            think(runner, LAUGH, 45);
        if (t == 212) {
            think(it, ALERT, 40);
            think(runner, LAUGH, 45);
        }
        if (t == 350)
            think(a, HEART, 38);
        if (t == 358)
            think(b, HEART, 30);
        break;
    }
    case CHAT: {
        summon(a, g->x - 25 * turn, g->y, 3);
        summon(b, g->x + 25 * turn, g->y + 2, 3);
        look_at(a, g->x);
        look_at(b, g->x);
        int line = (t - 40) / 50;
        if (t >= 40 && (t - 40) % 50 == 0 && line < 4)
            think(line % 2 ? b : a, topics[g->salt % (sizeof topics / sizeof *topics)][line], 48);
        break;
    }
    case CONGA: {
        double q = t / 450., x = W / 2. + turn * W * .37 * sin(q * tau * 1.25 - 1.57);
        summon(a, x, water_y(100) + water_y(42) * sin(q * tau * 3), 3.6);
        for (int k = 1; k < g->n; k++) {
            const Puppet *lead = &puppets[g->who[k - 1]];
            double v = fmax(.4, hypot(lead->vx, lead->vy));
            summon(g->who[k], lead->x - 33 * lead->vx / v, lead->y - 25 * lead->vy / v, 4.4);
        }
        if (t % 50 == 30)
            think(g->who[t / 50 % g->n], NOTE, 44);
        break;
    }
    case DANCE: {
        double q = t * .075;
        summon(a, g->x + 27 * cos(q), g->y + 16 * sin(q), 3.4);
        summon(b, g->x - 27 * cos(q), g->y - 16 * sin(q), 3.4);
        if (t == 90 || t == 190)
            think(t < 100 ? a : b, HEART, 55);
        break;
    }
    case NAP:
        summon(a, g->x, water_y(196), t < 270 ? 1.5 : 3);
        if (t % 70 == 65 && t < 250)
            think(a, SLEEPY, 62);
        if (t == 272)
            think(a, ALERT, 40);
        if (t > 272)
            summon(a, g->x, water_y(150), 4);
        break;
    default: {
        double x = landmark_x();
        summon(a, x + turn * 30, floor_y(196), 2.8);
        look_at(a, x);
        if (t == 80)
            think(a, HUH, 55);
        if (t == 150)
            think(a, g->salt % 3 ? IDEA : ALERT, 40);
        if (t == 200)
            think(a, HOLIDAY ? PRESENT : STAR, 45);
    }
    }
}

static void tick_games(int quiet, int busy_stage) {
    for (int k = 0; k < 2; k++) {
        Game *g = &games[k];
        for (int j = 0; g->length && j < g->n; j++)
            if (!puppets[g->who[j]].on && g->t)
                g->length = 0;
        if (!g->length) {
            if (g->wait > 0)
                g->wait--;
            else if (!quiet && !(k && busy_stage)) {
                start_game(g);
                g->wait = 40 + dice(110);
            }
        }
        if (g->length) {
            play_game(g);
            if (++g->t >= g->length)
                g->length = 0;
        }
    }
}
static void dismiss_cast(void) {
    memset(puppets, 0, sizeof puppets);
    games[0].length = games[1].length = 0;
    games[0].wait = 60;
    games[1].wait = 200;
}
