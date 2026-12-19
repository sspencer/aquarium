typedef struct {
    int type, laps;
    double x, y, rx, ry, phase, size;
} Route;
typedef struct {
    double x, y;
} Point;

// Phase modulation produces short bursts followed by longer coasts.
// The second oscillation prevents the return trip retracing the outward one.
static double heading_phase(Route r, double p) {
    double t = r.laps * p + r.phase;
    return t + .064 * sin(4 * t) + .035 * sin(9 * t + .7);
}

// The same angle drives lateral motion and travel toward/away from the glass.
// The strongest depth change occurs at a reversal. Vary the reach on each lap.
static double swim_depth(Route r, double p, int id) {
    double a = heading_phase(r, p);
    double reach = .39 + .055 * sin(p + id * 2.4);
    double turn = cos(a) + .095 * sin(id * 2.7 + 3 * p);
    double sign = (id % 2) ? 1 : -1;
    return .5 + sign * reach * tanh(2.25 * turn) + .045 * sin(3 * p + id);
}

static Point position(Route r, double p) {
    double t = r.laps * p + r.phase;
    double a = heading_phase(r, p);
    return (Point){r.x + r.rx * sin(a), r.y + r.ry * (.69 * cos(a) + .31 * sin(3 * t + r.phase)) +
                                            2 * sin(11 * p + r.phase)};
}
static double encounter(Point a, Point b, double radius) {
    double d = hypot(a.x - b.x, a.y - b.y) / radius;
    return d < 1 ? (1 - d * d) * (1 - d * d) : 0;
}

// Live events have their own timeline. Exports keep the fixed preview timing.
#ifdef LIVE
static int event_frame;
static double crab_offset, turtle_offset;
#else
static const double crab_offset = 0, turtle_offset = 0;
#endif
static int event_time(int n) {
#ifdef LIVE
    (void)n;
    return event_frame;
#else
    return n;
#endif
}
#include "theme.h"
#ifdef LIVE
#include "visitors.h"
#else
enum { SCHOOL = 9, INDIVIDUALS = 5 };
#endif
static void swimmer(Route r, double p, Point pos, int id) {
    int k = r.type, w = widths[k], h = heights[k];
    const Color *c = palettes[k];
    const char **sprite = sprites[k];
#ifdef LIVE
    if (k != 2) {
        const Visitor *v = &visitors[id];
        k = v->species;
        sprite = k == 6 ? butterfly : k == 7 ? wrasse : sprites[k];
        w = k == 6 ? 18 : k == 7 ? 26 : widths[k];
        h = k == 6 ? 14 : k == 7 ? 9 : heights[k];
        c = colors[v->color];
    } else if (id >= SCHOOL) {
        c = colors[2];
    }
#endif
    Point next = position(r, p + .004), prev = position(r, p - .004);
    double dx = (next.x - prev.x) / .008, dy = (next.y - prev.y) / .008;
    double speed = fabs(dx) / (r.rx * r.laps);
    double radial = sin(heading_phase(r, p));
    double yaw = tanh(4.3 * sqrt(fmax(0, 1 - radial * radial)));
    double scale = r.size;
    double beat = (k == 2 ? 78 : 44) * p + 2 * sin(6 * (r.laps * p + r.phase)) + r.phase;
    int x = lround(pos.x), y = lround(pos.y), dir = dx < 0 ? -1 : 1;
    // Project body length and thickness separately. Keep the dorsal ridge
    // and stripes visible until the narrowest part of the turn.
    double thickness = k == 4 ? .26 : k == 2 ? .19 : .17;
    int width = lround(w * scale * hypot(yaw, thickness * (1 - yaw)));
    int height = lround(h * scale);
    if (width < 3)
        width = 3;
    int hat = (k == 0 || k == 4);
    int brim = lround(scale * (2.2 + 2.2 * yaw));
    if (yaw < .19) {
        int trim = k == 1 || k == 5 || k == 2 ? 0 : height / 8;
        for (int j = 0; j < height; j++) {
            if (j < trim || j >= height - trim)
                continue;
            double t = (j + .5 - trim) / (height - 2 * trim);
            int span = lround((width - 1) * .5 * pow(sin(t * tau / 2), .65));
            int v = y - height / 2 + j;
            box(x - span, v, span * 2 + 1, 1, INK);
            if (span > 0)
                box(x - span + 1, v, span * 2 - 1, 1, t < .3 ? c[3] : t > .62 ? c[4] : c[2]);
        }
        // Show the tail rather than eyes when turning into deeper water.
        if (swim_depth(r, p + .002, id) > swim_depth(r, p - .002, id)) {
            int reach = height / 4;
            for (int j = -reach; j <= reach; j++) {
                int w = 1 + abs(j) / 3;
                box(x - w, y + j, 2 * w + 1, 1, c[1]);
                dot(x, y + j, c[3]);
            }
        } else
            for (int side = -1; side <= 1; side += 2) {
                if (k != 2) {
                    int u = x + side * (width / 2);
                    box(u - (side > 0 ? 1 : 0), y - height / 10 - 1, 2, 3, INK);
                    dot(u, y - height / 10 - 1, 0xffffff);
                    for (int j = 0; j < 3; j++)
                        dot(u + side * j, y + 1 + j, c[3]);
                }
                if (k == 2)
                    dot(x + side, y, c[5]);
            }
        if (hat)
            draw_hat(x, y - height / 2 + trim, 1, brim, p);
        return;
    }
    // Sample the sprite by column to keep the silhouette solid as it turns.
    for (int i = 0; i < width; i++) {
        int u = (2 * i + 1) * w / (2 * width);
        double f = (double)i / width, tail = fmax(0, 1 - f * 1.65);
        int offset = lround((i - width * .5) * .32 * tanh(dy / (18 + fabs(dx))) +
                            scale * tail * tail * (1.1 + fmin(speed, 1.5)) * sin(beat - 5 * f));
        for (int j = 0; j < height; j++) {
            const char *row = sprite[j * h / height];
            if (u >= (int)strlen(row) || row[u] == ' ')
                continue;
            dot(x + dir * (i - width / 2), y + j - height / 2 + offset,
                c[row[u] == '#' ? 0 : row[u] - '0']);
        }
    }
    if ((k == 0 || k == 4) && yaw > .6) {
        int u = x - dir * width / 10, v = y + height / 10;
        int fin = 1 + lround((1 + sin(beat * .5 + r.phase)) * scale);
        oval(u, v, width / 10, fin + 1, c[1]);
        oval(u, v - 1, width / 12, fin, c[3]);
    }
    if (hat)
        draw_hat(x + dir * width / 6, y - height / 2 + 1, 1, brim, p);
}

static void crab(int x, int y, double p, double alert) {
    crab_decor(p);
    for (int s = -1; s <= 1; s += 2) {
        for (int j = 0; j < 3; j++) {
            int u = x + s * (6 + j * 3), v = y + 3 - j + lround(sin(37 * p + j + s));
            box(u - 1, v, 3, 5, INK);
            box(u, v, 1, 4, 0xf64445);
        }
        int u = x + s * 14, v = y - 5 + lround(2 * sin(8 * p + s) - 8 * alert);
        if (s > 0)
            claw_pose(&u, &v, p);
        for (int j = 0; j <= y - v; j++) {
            int a = u - s * lround(5. * j / (y - v) + 3 * sin(3.14 * j / (y - v)));
            box(a - 2, v + j, 5, 1, INK);
            box(a - 1, v + j, 3, 1, 0xdb2543);
        }
        oval(u, v, 5, 5, INK);
        oval(u, v, 4, 4, 0xff4254);
        box(u - 1, v - 5, 2, 5, INK);
        box(u + 1, v - 3, 2, 2, 0xffab74);
    }
    oval(x, y, 11, 6, INK);
    oval(x, y, 10, 5, 0xd5264c);
    oval(x, y - 1, 9, 3, 0xff6249);
    for (int s = -1; s <= 1; s += 2) {
        oval(x + s * 4, y - 5, 3, 4, INK);
        oval(x + s * 4, y - 5, 2, 3, 0xfff2bd);
        box(x + s * 4, y - 6, 2, 3, INK);
    }
    draw_hat(x, y - 11, 1, 7, p);
}
// A swept, tapered foreflipper pivots from the shoulder.
static void flipper(int x, int y, int d, double stroke, int far) {
    for (int layer = 0; layer < 2; layer++)
        for (int j = 16; j >= 0; j--) {
            double t = j / 16.;
            int u = x + d * lround(t * (12 * stroke - 5) - 5 * t * t);
            int v = y + lround(t * (12 - 5 * stroke * stroke) + 3 * sin(t * 3));
            int r = lround(3 * (1 - t * t));
            if (!layer) {
                oval(u, v, r + 1, r + 1, INK);
                continue;
            }
            if (r)
                oval(u, v, r, r, far ? 0x15615b : 0x37ae85);
            if (!far && j % 5 == 2)
                dot(u + d, v, 0xbafa94);
        }
}
static void turtle(int x, int y, int d, double p) {
    // clang-format off
static const char *shell[] = {
    "             ###########",
    "          ###43333333444###",
    "        ##44322222222333443##",
    "      ##332132222222213333343#",
    "     #332221322222222133333323#       #######",
    "    #32222111222222211122222223#    ##7777776##",
    "   #3222113321111111222111222223#  #776666##666#",
    "  #322113322222112222222221122223##7666666#86666#",
    " #2112222222222112222222222211222#66665666666666#",
    "##11111111111111111111111111111111#656666699999#",
    " #44444444444444444444444444444444#5599999999##",
    "  ####99999999999999999999999999999##########",
    "      ####99999999999999999999####",
    "          ####################",
    NULL
};
    // clang-format on
    const Color pal[] = {INK,      0x154145, 0x157865, 0x55be72, 0xdbed86,
                         0x248671, 0x77ce72, 0xc5ed81, 0xffffff, 0xffd88a};
    double stroke = sin(11 * p + .34 * sin(11 * p));
    flipper(x + d * 12, y + 2, d, sin(11 * p + .8), 1);
    for (int layer = 0; layer < 2; layer++)
        for (int j = 0; j < 11; j++) {
            int v = y + 3 + lround(j * (.38 + .2 * stroke));
            if (!layer) {
                oval(x - d * (11 + j), v, 3, 3, INK);
                continue;
            }
            oval(x - d * (11 + j), v, 2, 2, 0x439976);
        }
    for (int j = 0; shell[j]; j++)
        for (int i = 0; shell[j][i]; i++) {
            char c = shell[j][i];
            if (c != ' ')
                dot(x + d * (i - 18), y + j - 8, pal[c == '#' ? 0 : c - '0']);
        }
    flipper(x + d * 10, y + 2, d, stroke, 0);
    draw_hat(x + 22 * d, y - 6, d, 6, p);
}
// Larger depth values are farther from the glass. Sort by the same value
// that drives apparent size and water tint, including hats and fins.
typedef struct {
    Route route;
    Point pos;
    double depth;
    int id;
} Swimmer;
enum { TURTLE = 6, SIDE_LEFT, SIDE_RIGHT };
static void paint_school(Swimmer *list, int count, double p) {
    for (int i = 1; i < count; i++) {
        Swimmer item = list[i];
        int j = i;
        while (j > 0 && list[j - 1].depth < item.depth) {
            list[j] = list[j - 1];
            j--;
        }
        list[j] = item;
    }
    int front_drawn = 0;
    for (int i = 0; i < count; i++) {
        Swimmer item = list[i];
        if (!front_drawn && item.depth < .40) {
            sprite_haze = 0;
            overlay_piers();
            front_drawn = 1;
        }
        Point pos = item.pos;
        sprite_haze = .34 * item.depth;
        switch (item.route.type) {
        case TURTLE:
            turtle(pos.x, pos.y, cos(p + turtle_offset + 3.55) > 0 ? 1 : -1, p);
            break;
        case SIDE_LEFT:
        case SIDE_RIGHT:
            side_swimmer(pos.x, pos.y, p, item.route.type == SIDE_RIGHT);
            break;
        default:
            item.route.size *= 1.15 - .30 * item.depth;
            swimmer(item.route, p, pos, item.id);
        }
    }
    sprite_haze = 0;
    if (!front_drawn)
        overlay_piers();
}
#ifdef LIVE
enum {
    COUNT = SCHOOL + SCHOOL2 + 1 + MAX_SIDES + INDIVIDUALS,
    OFFSETS = INDIVIDUALS + 2,
    LIVE_IND_BASE = SCHOOL + SCHOOL2 + 1 + MAX_SIDES
};
static Swimmer paths[FRAMES][COUNT];
static unsigned char active_slot[COUNT];
#else
enum { COUNT = SCHOOL + 3 + INDIVIDUALS, OFFSETS = INDIVIDUALS + 1 };
static Swimmer paths[FRAMES][COUNT];
#endif
static double alerts[FRAMES];

// Exports use zero offsets. Live mode updates the schools and each soloist independently.
static double offsets[OFFSETS];
static void initial_paths(int n) {
    double p = tau * n / FRAMES;
    double sx = (double)W / REF_W, sy = water_h() / 225.0;
    Route routes[INDIVIDUALS] = {
        {0, 1, 241 * sx, 71 * sy, 273 * sx, 19 * sy, -.49, 1.85},
        {1, 1, 226 * sx, 115 * sy, 102 * sx, 30 * sy, 2.59, 1.9},
        {3, 2, 242 * sx, 143 * sy, 278 * sx, 21 * sy, 4.04, 1.55},
        {4, 1, 239 * sx, 177 * sy, 102 * sx, 13 * sy, 1.02, 1.48},
        {5, 1, 248 * sx, 84 * sy, 146 * sx, 20 * sy, 1.05, 1.55},
    };
#ifdef LIVE
    static const int extra_types[] = {0, 3, 1, 4, 5};
    for (int i = 5; i < INDIVIDUALS; i++) {
        int k = i - 5;
        double y_ref = 54.0 + fmod(k * 47.0, 126.0);
        int laps = (k % 3 == 2) ? 2 : 1;
        double ry = 14.0 + (k * 7 % 11);
        double phase = fmod(1.72 + k * 2.39996, tau);
        routes[i] = (Route){extra_types[k % 5], laps, 240 * sx, y_ref * sy,
                            (220 + (k * 17 % 50)) * sx, ry * sy, phase, 1.55};
    }
    Population pop = current_population();
#endif
    for (int i = 0; i < INDIVIDUALS; i++)
        routes[i].phase += offsets[i];
#ifdef LIVE
    for (int i = 0; i < pop.solo; i++)
        visit_route(&routes[i], i, p);
#endif
    Swimmer *list = paths[n];
    int count = 0;
    Point bottom_fish = position(routes[3], p);
#ifdef LIVE
    double alert = pop.crab ? encounter(bottom_fish, (Point){crab_x(p + crab_offset), floor_y(221)}, 72) : 0;
#else
    double alert = encounter(bottom_fish, (Point){crab_x(p + crab_offset), floor_y(221)}, 72);
#endif
    bottom_fish.y -= 14 * alert;
    for (int i = 0; i < SCHOOL; i++) {
        // Stagger each turn and preserve space between neighbors.
        Route r = {2,
                   2,
                   230 * sx + (i % 3 - 1) * 24 + 3 * sin(4 * p + i * 3.7),
                   127 * sy + (i / 3 - 1) * 13 + 4 * sin(5 * p + 2 * i),
                   112 * sx,
                   26 * sy,
                   offsets[INDIVIDUALS] + .14 * (i / 3) + .024 * sin(i * 4.),
                   .94 + .1 * cos(i)};
        Point small = position(r, p);
        double depth = swim_depth(r, p, i);
#ifdef LIVE
        active_slot[count] = i < pop.school1;
#endif
        list[count++] = (Swimmer){r, small, depth, i};
    }
#ifdef LIVE
    for (int i = 0; i < SCHOOL2; i++) {
        int id = SCHOOL + i;
        Route r = {2,
                   2,
                   252 * sx + (i % 3 - 1) * 22 + 3 * sin(4 * p + id * 3.1),
                   82 * sy + (i / 3) * 14 - 7 + 4 * sin(5 * p + 2 * id),
                   132 * sx,
                   22 * sy,
                   offsets[INDIVIDUALS + 1] + 2.8 + .15 * (i / 3) + .024 * sin(id * 4.),
                   .86 + .08 * cos(id)};
        Point small = position(r, p);
        double depth = swim_depth(r, p, id);
        active_slot[count] = i < pop.school2;
        list[count++] = (Swimmer){r, small, depth, id};
    }
#endif
    double turtle_rx = W / 2.0 + 45.0;
#ifdef LIVE
    active_slot[count] = pop.turtle != 0;
#endif
    list[count++] = (Swimmer){{.type = TURTLE},
                              {W / 2.0 + turtle_rx * sin(p + turtle_offset + 3.55),
                               43 * sy + 8 * sin(3 * p) + 2 * sin(11 * p)},
                              .5 - .35 * cos(p + turtle_offset + 3.55),
                              0};
    double left_x = W < REF_W ? 68 * sx : 68;
    double right_x = W < REF_W ? 416 * sx : W - 64;
    double side_amp = fmin(1.0, sx);
#ifdef LIVE
    active_slot[count] = pop.sides >= 1;
#endif
    list[count++] = (Swimmer){{.type = SIDE_LEFT},
                              {left_x + 29 * side_amp * cos(p),
                               92 * sy + 20 * sy * sin(2 * p) + 4 * sin(17 * p)},
                              .5 + .34 * cos(p),
                              0};
#ifdef LIVE
    active_slot[count] = pop.sides >= 2;
#endif
    list[count++] = (Swimmer){{.type = SIDE_RIGHT},
                              {right_x + 22 * side_amp * cos(2 * p),
                               114 * sy + 20 * sy * cos(3 * p) + 3 * sin(15 * p)},
                              .5 - .34 * cos(2 * p),
                              0};
#ifdef LIVE
    active_slot[count] = pop.sides >= 3;
    list[count++] = (Swimmer){{.type = SIDE_LEFT},
                              {W * 0.34 + 34 * cos(p + 2.1),
                               104 * sy + 22 * sy * sin(2 * p + 1.3) + 3 * sin(13 * p)},
                              .5 + .34 * cos(p + 2.1),
                              1};
    active_slot[count] = pop.sides >= 4;
    list[count++] = (Swimmer){{.type = SIDE_RIGHT},
                              {W * 0.66 + 30 * cos(2 * p + 1.1),
                               88 * sy + 20 * sy * cos(3 * p + 0.7) + 3 * sin(14 * p)},
                              .5 - .34 * cos(2 * p + 1.1),
                              1};
    active_slot[count] = pop.sides >= 5;
    list[count++] = (Swimmer){{.type = SIDE_LEFT},
                              {W * 0.22 + 26 * cos(p + 4.0),
                               138 * sy + 18 * sy * sin(2 * p + 2.5) + 3 * sin(12 * p)},
                              .5 + .34 * cos(p + 4.0),
                              2};
    active_slot[count] = pop.sides >= 6;
    list[count++] = (Swimmer){{.type = SIDE_RIGHT},
                              {W * 0.78 + 26 * cos(2 * p + 3.4),
                               68 * sy + 18 * sy * cos(3 * p + 1.9) + 3 * sin(16 * p)},
                              .5 - .34 * cos(2 * p + 3.4),
                              2};
#endif
    for (int i = 0; i < INDIVIDUALS; i++) {
        Route r = routes[i];
        double depth = swim_depth(r, p, i);
#ifdef LIVE
        active_slot[count] = i < pop.solo;
#endif
        list[count++] = (Swimmer){r, i == 3 ? bottom_fish : position(r, p), depth, i};
    }
    for (int i = 0; i < count; i++)
        if (list[i].route.type < TURTLE)
            list[i].pos = adjust_path(list[i].pos, event_time(n), list[i].route.type);
    alerts[n] = alert;
}

// Half extents include fins and headwear. A consistent passing side keeps
// two swimmers from changing their minds halfway through a close approach.
static const double half_w[] = {25, 18, 6, 29, 16, 20, 29, 14, 16};
static const double half_h[] = {20, 18, 6, 12, 15, 12, 16, 15, 15};
static const int lane[] = {2, 5, 6, 10, 11, 3, 1, 4, 4};
static int order(const Swimmer *a) {
#ifdef LIVE
    if (a->route.type == 2)
        return a->id >= SCHOOL ? 3 + (a->id - SCHOOL) / 3 : 6 + a->id / 3;
    return lane[a->route.type] + (a->route.type < TURTLE ? a->id % 3 : 0);
#else
    return lane[a->route.type] + (a->route.type == 2 ? a->id / 3 : 0);
#endif
}

static void separate(Swimmer *school, double *desired) {
    for (int i = 0; i < COUNT; i++)
        for (int j = i + 1; j < COUNT; j++) {
#ifdef LIVE
            if (!active_slot[i] || !active_slot[j])
                continue;
#endif
            Swimmer *a = &school[i], *b = &school[j];
            int ka = a->route.type, kb = b->route.type;
            double dx = fabs(a->pos.x - b->pos.x), dz = fabs(a->depth - b->depth);
            double range = half_w[ka] + half_w[kb] + 8;
            if (dx >= range + 24 ||
                (order(a) == order(b) && dx > half_w[ka] + half_w[kb] + 1))
                continue;
            double x = fmax(0, dx - range) / 24, z = fmax(0, dz - .22) / .46;
            double gap =
                (half_h[ka] + half_h[kb] + 8) * (1 - x * x) * (1 - .28 * fmin(1, z * z));
            int top = order(a) < order(b) ? i : j, bottom = top == i ? j : i;
            double push = gap + desired[top] - desired[bottom];
            if (push <= 0)
                continue;
            push *= 1 - x * x;
            double share = school[top].route.type == TURTLE ? .12 : .5;
            desired[top] -= share * push;
            desired[bottom] += (1 - share) * push;
        }
}

#ifdef LIVE
// Keep momentum across the 900-frame scenery boundary. Slowly change cruising
// speed so that different fish meet on each pass, without abrupt changes in yaw.
static void live_paths(int n) {
    static double speed[OFFSETS], target[OFFSETS], previous[COUNT];
    static unsigned char was_active[COUNT];
    static int started, pause, last_wh;
    static double crab_rate, turtle_rate;
    int wh = water_h();
    if (!started) {
        crab_offset = tau * pick(1000) / 1000.;
        turtle_offset = tau * pick(1000) / 1000.;
        last_wh = wh;
    } else if (last_wh != wh) {
        double ratio = (double)wh / last_wh;
        for (int i = 0; i < COUNT; i++)
            previous[i] *= ratio;
        last_wh = wh;
    }
    if (n % 150 == 0) {
        crab_rate = -.003 + pick(3000)*.000001;
        turtle_rate = -.001 + pick(2000)*.000001;
    }
    crab_offset += crab_rate;
    turtle_offset += turtle_rate;
    if (pause) {
        pause--;
    } else if (++event_frame == FRAMES) {
        event_frame = 0;
        pause = 30 * (15 + pick(55));
        next_event();
    }
    double drag = W > REF_W ? (1.0 - sqrt((double)REF_W / W)) * (tau / FRAMES) : 0.0;
    for (int i = 0; i < OFFSETS; i++) {
        if (!started)
            offsets[i] = tau * pick(10000) / 10000.;
        if (n % 90 == 0)
            target[i] = (pick(2001) - 1000) * .000002;
        double cruise = i >= INDIVIDUALS ? 0 : visitors[i].target_speed;
        speed[i] += .025 * (target[i] + cruise - speed[i]);
        offsets[i] = fmod(offsets[i] + speed[i] - drag + tau, tau);
    }
    initial_paths(n);
    double y[COUNT];
    double ymin = water_y(29), ymax = water_y(191);
    for (int i = 0; i < COUNT; i++)
        y[i] = paths[n][i].pos.y;
    for (int pass = 0; pass < 10; pass++) {
        separate(paths[n], y);
        for (int i = 0; i < COUNT; i++)
            y[i] = fmax(ymin, fmin(ymax, y[i]));
    }
    for (int i = 0; i < COUNT; i++) {
        if (started && was_active[i])
            y[i] = previous[i] + fmax(-3, fmin(3, .25 * (y[i] - previous[i])));
        previous[i] = paths[n][i].pos.y = y[i];
        was_active[i] = active_slot[i];
    }
    started = 1;
}
#else
static void plan_paths(void) {
    static double home[FRAMES][COUNT], desired[FRAMES][COUNT];
    double ymin = water_y(29), ymax = water_y(191);
    for (int n = 0; n < FRAMES; n++) {
        initial_paths(n);
        for (int i = 0; i < COUNT; i++)
            home[n][i] = paths[n][i].pos.y;
    }
    // Project away from potential collisions, then spread the adjustment
    // over neighboring frames. Wrap the lookahead through the loop seam.
    for (int pass = 0; pass < 36; pass++) {
        for (int n = 0; n < FRAMES; n++) {
            Swimmer *school = paths[n];
            for (int i = 0; i < COUNT; i++)
                desired[n][i] = school[i].pos.y + .035 * (home[n][i] - school[i].pos.y);
            separate(school, desired[n]);
        }
        for (int n = 0; n < FRAMES; n++)
            for (int i = 0; i < COUNT; i++) {
                double y = 0;
                for (int j = -6; j <= 6; j++)
                    y += (7 - abs(j)) * desired[(n + j + FRAMES) % FRAMES][i];
                paths[n][i].pos.y = fmax(ymin, fmin(ymax, y / 49));
            }
    }
}
static void smooth_paths(void) {
    double smoothed[FRAMES];
    for (int i = 0; i < COUNT; i++) {
        for (int n = 0; n < FRAMES; n++) {
            double y = 0;
            for (int j = -8; j <= 8; j++)
                y += (9 - abs(j)) * paths[(n + j + FRAMES) % FRAMES][i].pos.y;
            smoothed[n] = y / 81;
        }
        for (int n = 0; n < FRAMES; n++)
            paths[n][i].pos.y = smoothed[n];
    }
}
#endif
static void reef(int n, double p) {
    Swimmer list[COUNT];
    int count = 0;
#ifdef LIVE
    for (int i = 0; i < COUNT; i++)
        if (active_slot[i])
            list[count++] = paths[n][i];
    paint_school(list, count, p);
    if (current_population().crab)
        crab(crab_x(p + crab_offset), floor_y(235), p + crab_offset, alerts[n]);
#else
    memcpy(list, paths[n], sizeof list);
    count = COUNT;
    paint_school(list, count, p);
    crab(crab_x(p + crab_offset), floor_y(235), p + crab_offset, alerts[n]);
#endif
}
