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
// How a directed fish carries itself this frame, and what is on its mind.
typedef struct {
    int on, icon, age, life;
    double face, vx, vy, grow;
} Pose;
static void backstage(void);
#include "theme.h"
#include "fish_body.h"
#ifdef LIVE
#include "visitors.h"
#else
enum { SCHOOL = 9, INDIVIDUALS = 5 };
#endif
// Signed width of a fish on its own route: -1 or 1 in profile, near 0 mid-turn.
static double natural_face(Route r, double p) {
    double radial = sin(heading_phase(r, p));
    double yaw = tanh(4.3 * sqrt(fmax(0, 1 - radial * radial)));
    return cos(heading_phase(r, p)) < 0 ? -yaw : yaw;
}
static int fish_width(int type, int id) {
#ifdef LIVE
    static const int extra[] = {18, 26, 21, 24, 22};
    if (type != 2)
        type = visitors[id].species;
    if (type >= 6)
        return extra[type - 6];
#else
    (void)id;
#endif
    return widths[type];
}

static void swimmer(Route r, double p, Point pos, int id, double rush_dir, double pitch, Pose pose) {
    int k = r.type, w = fish_width(k, id), h = heights[k];
    const Color *c = palettes[k];
    const char **sprite = sprites[k];
#ifdef LIVE
    if (k != 2) {
        const Visitor *v = &visitors[id];
        k = v->species;
        if (k == 6) {
            sprite = butterfly;
            h = 14;
        } else if (k == 7) {
            sprite = wrasse;
            h = 9;
        } else if (k == 8) {
            sprite = idol;
            h = 18;
        } else if (k == 9) {
            sprite = anthias;
            h = 12;
        } else if (k == 10) {
            sprite = trigger;
            h = 14;
        } else {
            sprite = sprites[k];
            h = heights[k];
        }
        c = colors[v->color];
    } else {
        c = colors[shoals[id >= SCHOOL].color];
    }
#endif
    Point next = position(r, p + .004), prev = position(r, p - .004);
    double dx = (next.x - prev.x) / .008, dy = (next.y - prev.y) / .008;
    double speed = fabs(dx) / (r.rx * r.laps);
    double radial = sin(heading_phase(r, p));
    double yaw = tanh(4.3 * sqrt(fmax(0, 1 - radial * radial)));
    double scale = r.size;
    int x = lround(pos.x), y = lround(pos.y), dir = dx < 0 ? -1 : 1;
    if (rush_dir) {
        dir = rush_dir < 0 ? -1 : 1;
        yaw = fabs(rush_dir);
        speed = 2.0;
        dy = pitch * (18 + fabs(dx));
    }
    if (pose.on) {
        dir = pose.face < 0 ? -1 : 1;
        yaw = fmin(1, fabs(pose.face));
        speed = fmin(2, .4 + hypot(pose.vx, pose.vy) * .45);
        dx = pose.vx * FRAMES / tau;
        dy = pose.vy * FRAMES / tau;
        scale *= 1 + pose.grow;
    }
    double beat = (k == 2 ? 78 : 44) * p + 2 * sin(6 * (r.laps * p + r.phase)) + r.phase;
    // A stronger stroke against the current, with no phase jump at reversal.
    beat += .52 * fmax(0, -dir * flow) * yaw * sin(beat);
    // Project body length and thickness separately. Keep the dorsal ridge
    // and stripes visible until the narrowest part of the turn.
    double thickness = k == 4 ? .26 : k == 2 ? .19 : .17;
    int width = lround(w * scale * hypot(yaw, thickness * (1 - yaw)));
    int height = lround(h * scale);
    if (width < 3)
        width = 3;
    int hat = HOLIDAY ? k != 2 : 0;
    int brim = lround(scale * (2.2 + 2.2 * yaw));
    if (yaw < .19) {
        int trim = k == 1 || k == 5 || k == 2 || k == 8 ? 0 : height / 8;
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
            dress(id, x, y - height / 2 + trim, 1, brim, p);
        return;
    }
    // Reconstruct successive sparks from stroke phase, including on random-access stills.
    if (yaw > .55) {
        for (int j = 0; j < 4; j++) {
            double age = fmod(beat / tau + 100 + j * .25, 1);
            int u = x - dir * (width / 2 + 1 + lround(age * 15)) + lround(age * flow * 4);
            int v = y + lround((j % 2 ? 1 : -1) * (1 + age * (2 + j)));
            glow(u, v, 3, (Color)lround(55 * (1 - age)) * 0x000103);
            glow(u, v, 1, (Color)lround(80 * (1 - age)) * 0x010203);
        }
    }
    fish_body(sprite, w, h, c, x, y, dir, width, height, tanh(dy / (18 + fabs(dx))),
              scale * (1.1 + fmin(speed, 1.5)), beat);
    if ((k == 0 || k == 4) && yaw > .6) {
        int u = x - dir * width / 10, v = y + height / 10;
        int fin = 1 + lround((1 + sin(beat * .5 + r.phase)) * scale);
        oval(u, v, width / 10, fin + 1, c[1]);
        oval(u, v - 1, width / 12, fin, c[3]);
    }
    if (hat) {
        Fitting fit = measure(sprite, w, h, width, height);
        dress(id, x + dir * fit.hat_x, y + fit.hat_y, dir, brim, p);
        if (id % 3 == 1)
            red_nose(x + dir * fit.nose_x, y + fit.nose_y, p);
    }
}

static double alerts[FRAMES];
static void crab(int n, double motion) {
    double p = crab_phase(n, motion), alert = alerts[n];
    int x = crab_x(p), y = floor_y(235);
    crab_decor(event_time(n), p);
    for (int s = -1; s <= 1; s += 2) {
        for (int j = 0; j < 3; j++) {
            int u = x + s * (6 + j * 3), v = y + 3 - j + lround(sin(37 * motion + j + s));
            box(u - 1, v, 3, 5, INK);
            box(u, v, 1, 4, 0xf64445);
        }
        int u = x + s * 14, v = y - 5 + lround(2 * sin(8 * motion + s) - 8 * alert);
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
    double rush_dir, pitch;
    Pose pose;
} Swimmer;
enum { TURTLE = 6, SIDE_LEFT, SIDE_RIGHT };

static void sort_swimmers(Swimmer *list, int count) {
    for (int i = 1; i < count; i++) {
        Swimmer item = list[i];
        int j = i;
        while (j > 0 && list[j - 1].depth < item.depth) {
            list[j] = list[j - 1];
            j--;
        }
        list[j] = item;
    }
}

static void draw_swimmer_item(Swimmer item, double p) {
    Point pos = item.pos;
    sprite_haze = .34 * item.depth;
    switch (item.route.type) {
    case TURTLE: {
        int td = item.rush_dir ? item.rush_dir : (cos(p + turtle_offset + 3.55) > 0 ? 1 : -1);
        turtle(pos.x, pos.y, td, p);
        break;
    }
    case SIDE_LEFT:
    case SIDE_RIGHT:
#ifdef LIVE
        side_swimmer(pos.x, pos.y, p, item.route.type == SIDE_RIGHT, sides[item.id].color,
                     sides[item.id].kind);
#else
        side_swimmer(pos.x, pos.y, p, item.route.type == SIDE_RIGHT, 0,
                     item.route.type == SIDE_RIGHT);
#endif
        break;
    default:
        item.route.size *= 1.15 - .30 * item.depth;
        swimmer(item.route, p, pos, item.id, item.rush_dir, item.pitch, item.pose);
    }
}

// Insert each scenery layer between the swimmers on either side of it.
static void paint_through(Swimmer *list, int count, int *next, double depth, double p) {
    while (*next < count && list[*next].depth >= depth)
        draw_swimmer_item(list[(*next)++], p);
    sprite_haze = 0;
}

#ifdef LIVE
enum {
    COUNT = SCHOOL + SCHOOL2 + 1 + MAX_SIDES + INDIVIDUALS,
    OFFSETS = INDIVIDUALS + 2,
    LIVE_SIDE_BASE = SCHOOL + SCHOOL2 + 1,
    LIVE_IND_BASE = SCHOOL + SCHOOL2 + 1 + MAX_SIDES
};
static Swimmer paths[FRAMES][COUNT];
static unsigned char active_slot[COUNT];

// Rare foreground apex shark event: scares all fish off-screen, patrols the
// very top 2D layer in front of trees and plants, then lets the reef return.
enum { APEX_IDLE, APEX_APPROACH, APEX_SCATTER, APEX_SWIM, APEX_RECOVER };
static int apex_state = APEX_IDLE;
static int apex_timer = 0;
static int apex_dir = 1;
static int pursuers;
static double pursuit_x;
static double apex_x = -500, apex_y = 120;
static Shark apex_shark = {-500, 0, 0};
static double flee_x[COUNT], flee_y[COUNT], flee_vx[COUNT], flee_vy[COUNT];
static double flee_range[COUNT];
static unsigned char fleeing[COUNT];

static int panicked(void) {
    return apex_state == APEX_SCATTER || apex_state == APEX_SWIM || apex_state == APEX_RECOVER;
}

static double shark_nose(void) {
    return apex_x + apex_dir * 81;
}

// Distance from the entry wall to the tip of the snout, in either direction.
static double shark_reach(void) {
    return apex_dir > 0 ? shark_nose() : W - shark_nose();
}
#else
enum { COUNT = SCHOOL + 3 + INDIVIDUALS, OFFSETS = INDIVIDUALS + 1 };
static Swimmer paths[FRAMES][COUNT];
#endif

#include "cast.h"
#include "stories.h"
#include "feeding.h"

// Each school and soloist has its own phase offset.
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
        double ry = 14.0 + (k * 7 % 11);
        double phase = fmod(1.72 + k * 2.39996, tau);
        routes[i] = (Route){extra_types[k % 5], solo_laps(i), 240 * sx, y_ref * sy,
                            (220 + (k * 17 % 50)) * sx, ry * sy, phase, 1.55};
    }
    Population pop = current_population();
#endif
    for (int i = 0; i < INDIVIDUALS; i++)
        routes[i].phase += offsets[i];
#ifdef LIVE
    if (!panicked()) {
        for (int i = 0; i < pop.solo; i++)
            visit_route(&routes[i], i, p, pop.solo);
    } else {
        for (int i = 0; i < pop.solo; i++) {
            routes[i].x = W / 2.0;
            routes[i].rx = visitor_span(visitors[i].departing,
                                        visitors[i].inner_ratio ? visitors[i].inner_ratio : 0.35);
            routes[i].size = visitors[i].size > 0 ? visitors[i].size : 1.5;
        }
    }
    double rx1 = !panicked()
                     ? update_shoal(0, p, offsets[INDIVIDUALS], pop.school1)
                     : shoal_span(shoals[0].departing,
                                  shoals[0].inner_ratio ? shoals[0].inner_ratio : 0.25);
    double rx2 = !panicked()
                     ? update_shoal(1, p, offsets[INDIVIDUALS + 1], pop.school2)
                     : shoal_span(shoals[1].departing,
                                  shoals[1].inner_ratio ? shoals[1].inner_ratio : 0.25);
#endif
    Swimmer *list = paths[n];
    int count = 0;
    Point bottom_fish = position(routes[3], p);
    Point crab_pos = {crab_x(crab_phase(n, p)), floor_y(221)};
#ifdef LIVE
    double alert = pop.crab ? encounter(bottom_fish, crab_pos, 72) : 0;
#else
    double alert = encounter(bottom_fish, crab_pos, 72);
#endif
    bottom_fish.y -= 14 * alert;
    for (int i = 0; i < SCHOOL; i++) {
        // Stagger each turn and preserve space between neighbors.
#ifdef LIVE
        Route r = {2,
                   2,
                   W / 2.0 + (i % 3 - 1) * 24 + 3 * sin(4 * p + i * 3.7),
                   shoals[0].y_ref * sy + (i / 3 - (pop.school1 - 1) / 3 * .5) * 13 +
                       4 * sin(5 * p + 2 * i),
                   rx1,
                   26 * sy,
                   offsets[INDIVIDUALS] + .14 * (i / 3) + .024 * sin(i * 4.),
                   .94 + .1 * cos(i)};
#else
        Route r = {2,
                   2,
                   230 * sx + (i % 3 - 1) * 24 + 3 * sin(4 * p + i * 3.7),
                   127 * sy + (i / 3 - 1) * 13 + 4 * sin(5 * p + 2 * i),
                   112 * sx,
                   26 * sy,
                   offsets[INDIVIDUALS] + .14 * (i / 3) + .024 * sin(i * 4.),
                   .94 + .1 * cos(i)};
#endif
        Point small = position(r, p);
        double depth = swim_depth(r, p, i);
#ifdef LIVE
        active_slot[count] = !shoals[0].absent && i < pop.school1 && i < shoals[0].count;
#endif
        list[count++] = (Swimmer){r, small, depth, i, 0, 0, {0}};
    }
#ifdef LIVE
    for (int i = 0; i < SCHOOL2; i++) {
        int id = SCHOOL + i;
        Route r = {2,
                   2,
                   W / 2.0 + (i % 3 - 1) * 22 + 3 * sin(4 * p + id * 3.1),
                   shoals[1].y_ref * sy + (i / 3 - (pop.school2 - 1) / 3 * .5) * 14 +
                       4 * sin(5 * p + 2 * id),
                   rx2,
                   22 * sy,
                   offsets[INDIVIDUALS + 1] + 2.8 + .15 * (i / 3) + .024 * sin(id * 4.),
                   .86 + .08 * cos(id)};
        Point small = position(r, p);
        double depth = swim_depth(r, p, id);
        active_slot[count] = !shoals[1].absent && i < pop.school2 && i < shoals[1].count;
        list[count++] = (Swimmer){r, small, depth, id, 0, 0, {0}};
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
                              0,
                              0, 0, {0}};
    double left_x = W < REF_W ? 68 * sx : 68;
    double right_x = W < REF_W ? 416 * sx : W - 64;
    double side_amp = fmin(1.0, sx);
#ifdef LIVE
    static const int side_type[MAX_SIDES] = {
        SIDE_LEFT, SIDE_RIGHT, SIDE_LEFT, SIDE_RIGHT, SIDE_LEFT,
        SIDE_RIGHT, SIDE_LEFT, SIDE_RIGHT, SIDE_LEFT, SIDE_RIGHT};
    double side_base_x[MAX_SIDES] = {
        left_x + 29 * side_amp * cos(p),
        right_x + 22 * side_amp * cos(2 * p),
        W * 0.34 + 34 * cos(p + 2.1),
        W * 0.66 + 30 * cos(2 * p + 1.1),
        W * 0.22 + 26 * cos(p + 4.0),
        W * 0.78 + 26 * cos(2 * p + 3.4),
        W * 0.50 + 32 * cos(p + 5.2),
        W * 0.58 + 28 * cos(2 * p + 4.5),
        W * 0.42 + 30 * cos(p + 1.0),
        W * 0.88 + 24 * cos(2 * p + 2.2),
    };
    double side_base_y[MAX_SIDES] = {
        92 * sy + 20 * sy * sin(2 * p) + 4 * sin(17 * p),
        114 * sy + 20 * sy * cos(3 * p) + 3 * sin(15 * p),
        104 * sy + 22 * sy * sin(2 * p + 1.3) + 3 * sin(13 * p),
        88 * sy + 20 * sy * cos(3 * p + 0.7) + 3 * sin(14 * p),
        138 * sy + 18 * sy * sin(2 * p + 2.5) + 3 * sin(12 * p),
        68 * sy + 18 * sy * cos(3 * p + 1.9) + 3 * sin(16 * p),
        62 * sy + 18 * sy * sin(2 * p + 3.6) + 3 * sin(14 * p),
        142 * sy + 16 * sy * cos(3 * p + 2.8) + 3 * sin(13 * p),
        148 * sy + 16 * sy * sin(2 * p + 4.4) + 3 * sin(15 * p),
        150 * sy + 16 * sy * cos(3 * p + 5.1) + 3 * sin(12 * p),
    };
    double side_depth[MAX_SIDES] = {
        .5 + .38 * cos(p),
        .5 - .38 * cos(2 * p),
        .5 + .38 * cos(p + 2.1),
        .5 - .38 * cos(2 * p + 1.1),
        .5 + .38 * cos(p + 4.0),
        .5 - .38 * cos(2 * p + 3.4),
        .5 + .38 * cos(p + 5.2),
        .5 - .38 * cos(2 * p + 4.5),
        .5 + .38 * cos(p + 1.0),
        .5 - .38 * cos(2 * p + 2.2),
    };
    for (int k = 0; k < MAX_SIDES; k++) {
        double bx = fmax(30.0, fmin(W - 30.0, side_base_x[k] + sides[k].x_shift));
        double by = side_base_y[k];
        double ly = by + (-42.0 - by) * sides[k].lift;
        active_slot[count] = k < pop.sides && sides[k].state != 2;
        list[count++] = (Swimmer){{.type = side_type[k]}, {bx, ly}, side_depth[k], k, 0, 0, {0}};
    }
#else
    list[count++] = (Swimmer){{.type = SIDE_LEFT},
                              {left_x + 29 * side_amp * cos(p),
                               92 * sy + 20 * sy * sin(2 * p) + 4 * sin(17 * p)},
                              .5 + .38 * cos(p),
                              0,
                              0, 0, {0}};
    list[count++] = (Swimmer){{.type = SIDE_RIGHT},
                              {right_x + 22 * side_amp * cos(2 * p),
                               114 * sy + 20 * sy * cos(3 * p) + 3 * sin(15 * p)},
                              .5 - .38 * cos(2 * p),
                              0,
                              0, 0, {0}};
#endif
    for (int i = 0; i < INDIVIDUALS; i++) {
        Route r = routes[i];
        double depth = swim_depth(r, p, i);
#ifdef LIVE
        active_slot[count] = i < pop.solo && !visitors[i].absent;
#endif
        list[count++] = (Swimmer){r, i == 3 ? bottom_fish : position(r, p), depth, i, 0, 0, {0}};
    }
    Shark shark = patrol(event_time(n));
    double visible = ease((fmin(shark.x, W - shark.x) + 115) / 62);
    for (int i = 0; i < count; i++) {
        if (list[i].route.type >= TURTLE || !shark.d)
            continue;
        Point *pos = &list[i].pos;
        if (list[i].route.type == 2) {
            // Keep each row on its chosen side until the tail has cleared it.
            int row = (list[i].id % SCHOOL) / 3;
            int side = row == 1 ? (i % 2 ? -1 : 1) : (row ? 1 : -1);
            double along = (pos->x - shark.x) * shark.d;
            double weight = visible * ease((155 - along) / 82) * ease((along + 170) / 85);
            double gap = 43 + 5 * (i % 3);
            double dy = pos->y - shark.y;
            weight *= ease((105 - fabs(dy)) / 48);
            pos->y += side * weight * fmax(0, gap - side * dy);
            // Delay the trailing column along its heading. As the shark clears,
            // the shrinking delay accelerates those fish back into formation.
            double heading = cos(heading_phase(list[i].route, p));
            double trailing = fmax(0, (1 - i % 3) * heading);
            pos->x -= 15 * heading * trailing * weight;
        } else {
            Point nose = {shark.x + 60 * shark.d, shark.y};
            pos->y += encounter(*pos, nose, 125) * 19 * tanh((pos->y - water_y(158)) / 12);
        }
    }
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
            int ta = school[i].route.type, tb = school[j].route.type;
            if ((ta == SIDE_LEFT || ta == SIDE_RIGHT) && sides[school[i].id].lift > .05)
                continue;
            if ((tb == SIDE_LEFT || tb == SIDE_RIGHT) && sides[school[j].id].lift > .05)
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
static long lap_start;
static double prev_x[COUNT], previous[COUNT];
static unsigned char was_active[COUNT];

static void start_apex_shark(Population pop) {
    apex_state = APEX_APPROACH;
    apex_timer = 0;
    apex_dir = pick(2) ? 1 : -1;
    int school = pop.school1;
    pursuers = school >= 3 && pick(2) ? (school < 7 ? school : 7) : 0;
    pursuit_x = apex_dir > 0 ? -20 : W + 20;
    apex_x = apex_dir > 0 ? -130.0 : W + 130.0;
    apex_y = water_y(95 + pick(55));
    apex_shark = (Shark){-500, 0, 0};
}

static void scatter_reef(Population pop) {
    apex_state = APEX_SCATTER;
    for (int i = 0; i < COUNT; i++) {
        if (i >= LIVE_SIDE_BASE && i < LIVE_IND_BASE) {
            fleeing[i] = 0;
            continue;
        }
        if (was_active[i]) {
            fleeing[i] = 1;
            flee_x[i] = prev_x[i];
            flee_y[i] = puppets[i].on ? puppets[i].y : previous[i];
            // Fish already behind the nose can duck back past the shark.
            double ahead = (flee_x[i] - shark_nose()) * apex_dir;
            int dir = ahead < 0 ? -apex_dir : apex_dir;
            flee_vx[i] = dir * (0.6 + pick(10) * 0.05);
            flee_vy[i] = ((int)pick(21) - 10) * 0.08;
            flee_range[i] = fmax(45, .14 * W) + pick(24);
        } else {
            fleeing[i] = 0;
        }
    }
    scare_sides(pop.sides);
    dismiss_cast();
}

static void park_reef_after_apex(double p, Population pop) {
    for (int i = 0; i < INDIVIDUALS; i++) {
        double edge = (pick(2) ? 0.25 : 0.75) * tau;
        offsets[i] = fmod(edge - solo_laps(i) * p - solo_base_phase(i) + 4 * tau, tau);
        if (visitors[i].inner_ratio == 0)
            new_visitor(i, 1);
        visitors[i].prior_departing = visitors[i].departing = 1;
        visitors[i].prior_inner_ratio = visitors[i].inner_ratio = (145 + pick(50)) / (double)REF_W;
        visitors[i].outside = 1;
        visitors[i].absent = i < pop.solo ? 45 + pick(300) : 0;
    }
    for (int s = 0; s < 2; s++) {
        double edge = (pick(2) ? 0.25 : 0.75) * tau;
        offsets[INDIVIDUALS + s] = fmod(edge - 2.0 * p - shoal_phase(s, s ? pop.school2 : pop.school1) + 4 * tau, tau);
        if (shoals[s].inner_ratio == 0)
            refresh_shoal(s, s == 0 ? pop.school1 : pop.school2, 1);
        shoals[s].prior_departing = shoals[s].departing = 1;
        shoals[s].prior_inner_ratio = shoals[s].inner_ratio = (105 + pick(45)) / (double)REF_W;
        shoals[s].outside = 1;
        shoals[s].absent = 90 + pick(240);
    }
    double t_edge = (pick(2) ? 0.25 : 0.75) * tau;
    turtle_offset = fmod(t_edge - p - 3.55 + 4 * tau, tau);
    park_sides();
    memset(fleeing, 0, sizeof fleeing);
}

// Keep momentum across the looping scenery boundary. Slowly change cruising
// speed so that different fish meet on each pass, without abrupt changes in yaw.
static void live_paths(int n) {
    static double speed[OFFSETS], target[OFFSETS];
    static int started, pause, last_wh;
    static double crab_rate, turtle_rate;
    int wh = water_h();
    Population pop = current_population();
    double p = tau * n / FRAMES;
    if (!started) {
        dice_state = seed ^ 0x5bd1e995u;
        lap_start = 0;
        crab_offset = tau * pick(1000) / 1000.;
        turtle_offset = tau * pick(1000) / 1000.;
        crowd_level = crowd_target = 0.40 + pick(11) * 0.01;
        crowd_timer = 30 * (20 + pick(35));
        meal_wait = 30 * (10 + pick(21));
        apex_state = APEX_IDLE;
        apex_timer = 30 * 60 * (20 + pick(20));
        apex_shark = (Shark){-500, 0, 0};
        for (int i = 0; i < OFFSETS; i++)
            offsets[i] = tau * pick(10000) / 10000.;
        int start_vis = target_solo_count(pop.solo);
        for (int i = start_vis; i < pop.solo; i++) {
            double edge = (pick(2) ? 0.25 : 0.75) * tau;
            offsets[i] = fmod(edge - solo_laps(i) * p - solo_base_phase(i) + 4 * tau, tau);
            new_visitor(i, 1);
            visitors[i].prior_departing = visitors[i].departing = 1;
            visitors[i].prior_inner_ratio = visitors[i].inner_ratio = (145 + pick(50)) / (double)REF_W;
            visitors[i].outside = 1;
            visitors[i].absent = 30 * (3 + pick(25));
        }
        if (pop.school2 > 0 && pick(2) == 0) {
            double edge = (pick(2) ? 0.25 : 0.75) * tau;
            offsets[INDIVIDUALS + 1] = fmod(edge - 2.0 * p - shoal_phase(1, pop.school2) + 4 * tau, tau);
            refresh_shoal(1, pop.school2, 1);
            shoals[1].prior_departing = shoals[1].departing = 1;
            shoals[1].prior_inner_ratio = shoals[1].inner_ratio = (105 + pick(45)) / (double)REF_W;
            shoals[1].outside = 1;
            shoals[1].absent = 30 * (6 + pick(22));
        }
        init_sides(pop.sides);
        init_flounder();
        last_wh = wh;
    } else {
        if (n == 0)
            lap_start += FRAMES;
        if (last_wh != wh) {
            double ratio = (double)wh / last_wh;
            for (int i = 0; i < COUNT; i++) {
                previous[i] *= ratio;
                flee_y[i] *= ratio;
            }
            apex_y *= ratio;
            last_wh = wh;
        }
        if (--crowd_timer <= 0) {
            crowd_target = 0.30 + pick(26) * 0.01;
            crowd_timer = 30 * (25 + pick(40));
        }
        crowd_level += 0.002 * (crowd_target - crowd_level);

        // Rare top-level apex shark scheduler.
        if (apex_state == APEX_IDLE) {
            if (apex_timer > 0)
                apex_timer--;
            if (apex_timer <= 0 && pop.total > 0 && !show.on && meal_age < 0 &&
                (pause > 0 || event_frame == 0)) {
                start_apex_shark(pop);
                if (pause < 750)
                    pause = 750;
            }
        } else if (apex_state != APEX_RECOVER) {
            double step = 4.4 * (W + 260.0) / 740.0;
            // When the minnows double back, the shark coasts briefly,
            // then bolts as they close in on its tail.
            double progress = apex_dir > 0 ? apex_x : W - apex_x;
            if (apex_state == APEX_SWIM && pursuers && progress > .30 * W) {
                double gap = (apex_x - pursuit_x) * apex_dir - 113;
                double closing = fmin(step * 2.5, gap * .23);
                step *= .45 + 1.20 * ease(1 - gap / 65);
                pursuit_x += apex_dir * (step + closing);
            }
            apex_x += apex_dir * step;
            int sy = (int)lround(apex_y + 9.0 * sin(6 * p) + 2.5 * sin(15 * p));
            apex_shark = (Shark){(int)lround(apex_x), sy, apex_dir};
            if (apex_state == APEX_APPROACH && shark_reach() >= .12 * W)
                scatter_reef(pop);
            if ((apex_dir > 0 && apex_x > W + 135.0) || (apex_dir < 0 && apex_x < -135.0)) {
                apex_shark = (Shark){-500, 0, 0};
                apex_state = APEX_RECOVER;
                apex_timer = 45;
                park_reef_after_apex(p, pop);
            }
        } else if (apex_state == APEX_RECOVER) {
            pursuit_x += apex_dir * 8;
            if (--apex_timer <= 0) {
                apex_state = APEX_IDLE;
                apex_timer = 30 * 60 * (30 + pick(30));
            }
        }

        tick_sides(pop.sides, panicked(), meal_age >= 0);
        tick_flounder(panicked() || pop.total == 0);
        // When liveliness climbs, nudge one resting fish to swim back in soon.
        if (apex_state == APEX_IDLE && n % 45 == 0 &&
            visible_solo_count(pop.solo) < target_solo_count(pop.solo)) {
            int start = pop.solo > 0 ? pick((unsigned)pop.solo) : 0;
            for (int k = 0; k < pop.solo; k++) {
                int i = (start + k) % pop.solo;
                if (visitors[i].absent > 90) {
                    visitors[i].absent = 15 + pick(60);
                    break;
                }
            }
        }
    }
    tick_quiet(panicked(), !started);
    if (n % 150 == 0) {
        crab_rate = (-.003 + pick(3000) * .000001) / CALM;
        turtle_rate = (-.001 + pick(2000) * .000001) / CALM;
    }
    crab_offset += crab_rate;
    if (!panicked())
        turtle_offset += turtle_rate;
    if (apex_state != APEX_IDLE) {
        if (pause < 120)
            pause = 120;
    } else if (pause) {
        pause--;
    } else if (++event_frame == FRAMES) {
        event_frame = 0;
        pause = 30 * (15 + pick(55));
        next_event();
    }
    double pace = tick_meal();
    double drag = W > REF_W ? (1.0 - sqrt((double)REF_W / W)) * (tau / FRAMES) : 0.0;
    for (int i = 0; i < OFFSETS; i++) {
        if (n % 90 == 0)
            target[i] = (pick(2001) - 1000) * .000002 / CALM;
        double laps = i < INDIVIDUALS ? solo_laps(i) : 2.0;
        // Hold the routes while the fish are away so a visitor cannot
        // leave the tank or change species in the middle of a bite.
        if (panicked() || meal_age >= 0) {
            offsets[i] = fmod(offsets[i] - laps * (tau / FRAMES) + tau, tau);
            continue;
        }
        if (i < INDIVIDUALS && visitors[i].absent > 0) {
            offsets[i] = fmod(offsets[i] - solo_laps(i) * (tau / FRAMES) + tau, tau);
            if (--visitors[i].absent == 0)
                new_visitor(i, 0);
            continue;
        }
        if (i >= INDIVIDUALS && shoals[i - INDIVIDUALS].absent > 0) {
            int s = i - INDIVIDUALS;
            offsets[i] = fmod(offsets[i] - 2.0 * (tau / FRAMES) + tau, tau);
            if (--shoals[s].absent == 0)
                refresh_shoal(s, s == 0 ? pop.school1 : pop.school2, 0);
            continue;
        }
        if (i < INDIVIDUALS && puppets[LIVE_IND_BASE + i].on) {
            // Its own route waits, so the fish returns to where it left off.
            offsets[i] = fmod(offsets[i] - solo_laps(i) * (tau / FRAMES) + tau, tau);
            continue;
        }
        double cruise = i >= INDIVIDUALS ? 0 : visitors[i].target_speed;
        speed[i] += .025 * (target[i] + cruise - speed[i]);
        double base = laps * tau / FRAMES;
        double step = pace * (base + speed[i] - drag);
        offsets[i] = fmod(offsets[i] + step - base + tau, tau);
    }
    initial_paths(n);
    double ymin = water_y(29), ymax = water_y(191);
    if (panicked()) {
        alerts[n] = 1.0;
        int scattering = 0;
        double wscale = fmax(1.0, (double)W / REF_W);
        for (int i = 0; i < COUNT; i++) {
            if (i >= LIVE_SIDE_BASE && i < LIVE_IND_BASE) {
                int k = i - LIVE_SIDE_BASE;
                active_slot[i] = k < pop.sides && sides[k].state == 1;
                paths[n][i].pos.y += sides[k].shove *= .9;
                scattering |= active_slot[i];
                continue;
            }
            if (apex_state == APEX_RECOVER || !fleeing[i]) {
                active_slot[i] = 0;
                continue;
            }
            // Let the alarm spread from the nose across the reef. Even the
            // farthest fish take off when the shark reaches the middle third.
            double ahead = (flee_x[i] - shark_nose()) * apex_dir;
            if (flee_range[i] > 0 && ahead > flee_range[i] && shark_reach() < .37 * W) {
                // Fish caught mid-game are far from their routes; drift there, don't dart.
                double dx = paths[n][i].pos.x - flee_x[i], dy = paths[n][i].pos.y - flee_y[i];
                double drift = fmin(.1, 3 / fmax(.01, hypot(dx, dy)));
                flee_x[i] += drift * dx;
                flee_y[i] += drift * dy;
                paths[n][i].pos = (Point){flee_x[i], flee_y[i]};
                active_slot[i] = 1;
            } else {
                flee_range[i] = 0;
                int dir = flee_vx[i] >= 0 ? 1 : -1;
                double max_v = (6.8 + (i % 4) * 0.9) * wscale;
                flee_vx[i] += dir * 0.48 * wscale;
                if (fabs(flee_vx[i]) > max_v)
                    flee_vx[i] = dir * max_v;
                flee_x[i] += flee_vx[i];
                // A napper starts below the lane; hold it there rather than snap it up.
                double high = fmin(ymin, flee_y[i]), low = fmax(ymax, flee_y[i]);
                flee_y[i] = fmax(high, fmin(low, flee_y[i] + flee_vy[i]));
                paths[n][i].pos.x = flee_x[i];
                paths[n][i].pos.y = flee_y[i];
                paths[n][i].rush_dir = dir;
                if (flee_x[i] < -75.0 || flee_x[i] > W + 75.0) {
                    fleeing[i] = 0;
                    active_slot[i] = 0;
                } else {
                    active_slot[i] = 1;
                }
            }
            scattering |= active_slot[i];
        }
        if (apex_state == APEX_SCATTER && !scattering)
            apex_state = APEX_SWIM;
        if (apex_state == APEX_SWIM || apex_state == APEX_RECOVER) {
            for (int i = 0; i < pursuers; i++) {
                double x = pursuit_x - apex_dir * (i * 9 + 3 * sin(p * 22 + i));
                if (x < -10 || x > W + 10)
                    continue;
                Swimmer *fish = &paths[n][i];
                fish->pos = (Point){x, apex_y + 9 * sin(6 * p) + (i % 3 - 1) * 10 +
                                       3 * sin(25 * p + i)};
                fish->depth = .08;
                fish->rush_dir = apex_dir;
                active_slot[i] = 1;
            }
        }
        for (int i = 0; i < COUNT; i++) {
            prev_x[i] = paths[n][i].pos.x;
            previous[i] = paths[n][i].pos.y;
            was_active[i] = active_slot[i];
        }
        now = n;
        playbill[n] = (Cue){-1, 0, 0};
        started = 1;
        return;
    }
    double y[COUNT];
    for (int i = 0; i < COUNT; i++)
        y[i] = paths[n][i].pos.y;
    for (int pass = 0; pass < 10; pass++) {
        separate(paths[n], y);
        for (int i = 0; i < COUNT; i++) {
            int t = paths[n][i].route.type;
            if ((t == SIDE_LEFT || t == SIDE_RIGHT) && sides[paths[n][i].id].lift > 0.0)
                continue;
            y[i] = fmax(ymin, fmin(ymax, y[i]));
        }
    }
    for (int i = 0; i < COUNT; i++) {
        int t = paths[n][i].route.type;
        if (t == SIDE_LEFT || t == SIDE_RIGHT) {
            // Limit only the nudge from neighbors, so gliding in and out keeps its pace.
            double *shove = &sides[paths[n][i].id].shove, home = paths[n][i].pos.y;
            *shove = started && was_active[i]
                         ? *shove + fmax(-1.5, fmin(1.5, .15 * (y[i] - home - *shove)))
                         : 0;
            y[i] = home + *shove;
        } else if (started && was_active[i])
            y[i] = previous[i] + fmax(-1.5, fmin(1.5, .15 * (y[i] - previous[i])));
        prev_x[i] = paths[n][i].pos.x;
        previous[i] = paths[n][i].pos.y = y[i];
        was_active[i] = active_slot[i];
    }
    direct(n, meal_age >= 0 || pop.total == 0 || apex_timer <= 0);
    // Only now is everyone where they will be drawn, including fish still
    // on their way home from a story, so nobody jumps when the meal starts.
    if (apex_state == APEX_IDLE && meal_age < 0 && !show.on && !meal_wait &&
        apex_timer > LAST_BITE + RETURN_TIME) {
        last_bite = drop_food(paths[n]);
        if (last_bite)
            meal_age = 0;
        else
            meal_wait = 30;
    }
    feed_swimmers(paths[n], meal_age);
    for (int i = 0; i < COUNT; i++)
        prev_x[i] = paths[n][i].pos.x;
    started = 1;
}
#else
static void plan_paths(void) {
    static double home[FRAMES][COUNT], desired[FRAMES][COUNT];
    double ymin = water_y(29), ymax = water_y(191);
    meal_start = 75 + vary(4500, FRAMES - LAST_BITE - DIGEST_TIME - 120);
    for (int n = 0; n < FRAMES; n++) {
        double offset = cruise_offset(n);
        for (int i = 0; i < INDIVIDUALS; i++)
            offsets[i] = (i == 2 ? 2 : 1) * offset;
        offsets[INDIVIDUALS] = 2 * offset;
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
    // Rehearse the whole reel once, in order, so any frame can be drawn alone.
    dismiss_cast();
    dice_state = 20241;
    show.on = 0;
    show.wait = 40;
    for (int n = 0; n < FRAMES; n++)
        direct(n, 0);
    drop_food(paths[meal_start]);
    for (int age = 0; age < LAST_BITE + RETURN_TIME; age++)
        feed_swimmers(paths[meal_start + age], age);
}
#endif
static void draw_grounds(int n, double p, int show_crab, int show_pair) {
    sprite_haze = 0;
    garden(p);
    if (show_pair)
        seahorse_home();
    if (show_crab)
        crab(n, p);
    draw_flounder(n);
}
static void reef(int n, double p) {
    Swimmer list[COUNT];
    int count = 0;
#ifdef LIVE
    for (int i = 0; i < COUNT; i++)
        if (active_slot[i])
            list[count++] = paths[n][i];
    Population residents = current_population();
    int show_crab = residents.crab, show_pair = residents.pair, show_hermit = residents.hermit;
#else
    memcpy(list, paths[n], sizeof list);
    count = COUNT;
    int show_crab = 1, show_pair = 1, show_hermit = 1;
#endif
    sort_swimmers(list, count);
    int next = 0;
    paint_through(list, count, &next, .45, p);
    overlay_piers();
    paint_through(list, count, &next, .32, p);
    draw_food(n);
    draw_grounds(n, p, show_crab, show_pair);
    paint_through(list, count, &next, .18, p);
    foreground(n, p);
    paint_through(list, count, &next, 0, p);
    if (show_pair)
        seahorse_pair(tank_clock, waltz_time(n), playbill[n].salt);
    if (show_hermit)
        hermit(p);
    play_story(n, FRONT);
    for (int i = 0; i < count; i++) {
        Pose q = list[i].pose;
        if (q.on)
            thought(lround(list[i].pos.x + 7 * q.face), lround(list[i].pos.y) - 13, q.icon, q.age, q.life);
    }
#ifdef LIVE
    if (apex_shark.d) {
        draw_shark_styled(apex_shark, p, 1);
        draw_shark_hat(apex_shark, p);
    }
#endif
}
