// The live tank uses a separate clock for each route. Keep the silhouette,
// size and palette fixed until the last pixel has cleared the glass.
// clang-format off
static const char *butterfly[] = {
    "        ####", "      ##3443#", "     #3344333#", "    #334413333#",
    "## #33441133333#", "#3##3441133344#3#", " #33441133344#5#3#",
    "#3##4113333444#33#", "## #11333334444##", "    #133333344#",
    "     ##333444#", "       #3443#", "        #33#", "         ##", NULL
};
static const char *wrasse[] = {
    "    ###      ####", "##    #######3333####", "#3# ##333344443333333##",
    " #3#3444443333444443#53#", "  #22222222222222222###2##",
    " #1#1111111111111111111##", "#1# ##444444444444444##",
    "##    ####333########", "          ###", NULL
};
static const char *idol[] = {
    "###",
    " #4##",
    "  #43##",
    "   #343#",
    "    #343##",
    "     #3433##",
    "     #234321##",
    " #   #23432112##",
    "#3# ##23432112#5##",
    "#32##223432112##3###",
    "#3222223432112233443#",
    "#32##22343211222####",
    "#3# ##23432112##",
    " #   #234321##",
    "     #2343##",
    "      #34#",
    "      #4#",
    "       #",
    NULL
};
static const char *anthias[] = {
    "####",
    " #43##      ######",
    "  #432##  ##333333##",
    "   #322###3334443332##",
    "    #22222233443222##2#",
    "     #222222233222#54#2#",
    "     #221122222222####2#",
    "    #22111222222222222#",
    "   #322###1122444444##",
    "  #432##  ##11444###",
    " #43##      #####",
    "####",
    NULL
};
static const char *trigger[] = {
    "         ###",
    "        #433##",
    "       #343332##",
    " #    #332222222##",
    "#4#  #322211222222##",
    "#43##22211122222##22#",
    "#32222211222222#54#22#",
    "#32222222222333####22#",
    "#43##222223344433222#",
    "#4#  #223344444432##",
    " #    #122444444##",
    "       #112222##",
    "        #112##",
    "         ###",
    NULL
};
// clang-format on

static const Color colors[][6] = {
    {INK, 0x82154b, 0xff3469, 0xff8962, 0xffefaf, 0xffffff}, // coral rose & sunset
    {INK, 0x103987, 0x1779e8, 0x35e5ff, 0xf7fbff, 0xffffff}, // sapphire & cyan
    {INK, 0x963f10, 0xe88915, 0xffd630, 0xffffb7, 0xffffff}, // honey gold
    {INK, 0x3c217e, 0x9054ed, 0xff85cf, 0xffeccb, 0xffffff}, // orchid violet & pink
    {INK, 0x005055, 0x00b389, 0x90f778, 0xfff4d6, 0xffffff}, // jade teal & lime
    {INK, 0x90332e, 0xff583c, 0xffad53, 0xfffaf0, 0xffffff}, // vermilion & tangerine
    {INK, 0x121b63, 0x264de4, 0x4cc4ff, 0xffe135, 0xffffff}, // regal blue & lemon
    {INK, 0x1d1654, 0x3a2ca8, 0xffc83d, 0xfff3c4, 0xffffff}, // emperor indigo & gold
    {INK, 0x7c230d, 0xf25c19, 0xffa630, 0xffffff, 0xffffff}, // clownfish copper & pearl
    {INK, 0x0b4c5f, 0x13a8b8, 0xff758f, 0xffe8d6, 0xffffff}, // turquoise & coral
    {INK, 0x6e0e25, 0xd91e41, 0xff6b81, 0xe8f4ff, 0xffffff}, // ruby crimson & silver
    {INK, 0x0e544c, 0x22c7a9, 0x7fffe0, 0xf4ffe8, 0xffffff}, // mint lagoon & aqua
    {INK, 0x4d1247, 0xa82479, 0xf25ca2, 0xffe066, 0xffffff}, // plum berry & goldfin
    {INK, 0x20273d, 0x435275, 0xffd84d, 0xf5f8ff, 0xffffff}, // moorish slate & canary
    {INK, 0x2d5e1e, 0x6ec431, 0xd8f542, 0xd4f7ff, 0xffffff}, // chartreuse & sky
    {INK, 0x2a2f78, 0x6372e8, 0xa8b8ff, 0xffc482, 0xffffff}, // periwinkle & apricot
};
enum { NUM_FISH_COLORS = (int)(sizeof colors / sizeof *colors) };

enum {
    SCHOOL = 18,
    SCHOOL2 = 12,
    MAX_SIDES = 10,
    INDIVIDUALS = 72,
    MAX_CREATURES = 3 + 1 + 1 + MAX_SIDES + SCHOOL + SCHOOL2 + INDIVIDUALS
};

typedef struct {
    int species, color, outside, departing, prior_departing, absent;
    double inner_ratio, prior_inner_ratio, size, target_speed;
} Visitor;
static Visitor visitors[INDIVIDUALS];
static const int species_pool[] = {0, 1, 3, 4, 5, 6, 7, 8, 9, 10};

typedef struct {
    int color, count, outside, departing, prior_departing, absent;
    double inner_ratio, prior_inner_ratio, y_ref;
} Shoal;
static Shoal shoals[2];

typedef struct {
    int color, kind, state, timer;
    double climb, lift, x_shift; // Lift is the eased climb.
    double shove;                // How far neighbors have nudged it off its route.
} SideState;
static SideState sides[MAX_SIDES];

// Slowly drifting tank liveliness: ebbs between a quiet reef and a bustling one.
static double crowd_level = 0.72, crowd_target = 0.72;
static int crowd_timer = 0;

enum { CREATURES_AUTO = 0, CREATURES_DELTA = 1, CREATURES_EXACT = 2 };
static int creature_mode = CREATURES_AUTO;
static int creature_arg = 0;

typedef struct {
    int hermit, pair, crab, turtle, sides, school1, school2, solo, total;
} Population;

static Population plan_population(int w, int h, int mode, int arg) {
    double area = (double)w * h / (REF_W * REF_H);
    int auto_solo = (int)fmax(7, fmin(43, lround(11 * area)));
    int auto_sides = (int)fmax(2, fmin(6, lround(2.4 * area)));
    int auto_school1 = (int)fmax(7, fmin(14, lround(7 * area)));
    int auto_school2 = (int)fmax(5, fmin(10, lround(5 * area)));
    int auto_total = 3 + 1 + 1 + auto_sides + auto_school1 + auto_school2 + auto_solo;

    int target = auto_total;
    if (mode == CREATURES_DELTA)
        target = auto_total + arg;
    else if (mode == CREATURES_EXACT)
        target = arg;
    if (target < 0)
        target = 0;
    if (target > MAX_CREATURES)
        target = MAX_CREATURES;

    Population pop = {1, 2, 1, 1, auto_sides, auto_school1, auto_school2, auto_solo, auto_total};
    if (target > auto_total) {
        int extra = target - auto_total;
        for (int k = 1; k <= extra; k++) {
            if (k % 4 == 0 && pop.sides < MAX_SIDES)
                pop.sides++;
            else if (pop.solo < INDIVIDUALS)
                pop.solo++;
            else if (pop.sides < MAX_SIDES)
                pop.sides++;
            else if (pop.school1 < SCHOOL)
                pop.school1++;
            else if (pop.school2 < SCHOOL2)
                pop.school2++;
        }
    } else if (target < auto_total) {
        int drop = auto_total - target;
        while (drop > 0 && pop.solo > 3) {
            pop.solo--;
            drop--;
        }
        while (drop > 0 && pop.school2 > 0) {
            pop.school2--;
            drop--;
        }
        while (drop > 0 && pop.sides > 2) {
            pop.sides--;
            drop--;
        }
        while (drop > 0 && pop.school1 > 0) {
            pop.school1--;
            drop--;
        }
        while (drop > 0 && pop.sides > 0) {
            pop.sides--;
            drop--;
        }
        if (drop >= 2) {
            pop.pair = 0;
            drop -= 2;
        }
        if (drop > 0) {
            pop.hermit = 0;
            drop--;
        }
        while (drop > 0 && pop.solo > 0) {
            pop.solo--;
            drop--;
        }
        if (drop > 0 && pop.turtle > 0) {
            pop.turtle = 0;
            drop--;
        }
        if (drop > 0 && pop.crab > 0) {
            pop.crab = 0;
            drop--;
        }
    }
    pop.total = pop.hermit + pop.pair + pop.crab + pop.turtle + pop.sides + pop.school1 + pop.school2 + pop.solo;
    return pop;
}

static Population current_population(void) {
    return plan_population(W, H, creature_mode, creature_arg);
}

static int solo_laps(int i) {
    return i == 2 ? 2 : 1;
}

static double solo_base_phase(int i) {
    static const double base[5] = {-.49, 2.59, 4.04, 1.02, 1.05};
    return i < 5 ? base[i] : fmod(1.72 + (i - 5) * 2.39996, tau);
}

static int visible_solo_count(int limit) {
    int n = 0;
    for (int i = 0; i < limit; i++)
        if (!visitors[i].absent)
            n++;
    return n;
}

static int target_solo_count(int limit) {
    if (limit <= 0)
        return 0;
    int t = (int)lround(crowd_level * limit);
    int floor_min = limit >= 4 ? 2 : 1;
    if (t < floor_min)
        t = floor_min;
    if (t > limit)
        t = limit;
    return t;
}

static void new_visitor(int id, int first) {
    Visitor *v = &visitors[id];
    int species, color;
    // Always change color off-screen; ~25% of the time keep the same species
    // in a fresh color palette so familiar shapes show up in varied hues.
    int keep_species = !first && pick(4) == 0;
    if (keep_species) {
        species = v->species;
    } else {
        do {
            species = species_pool[pick(sizeof species_pool / sizeof *species_pool)];
        } while (!first && species == v->species);
    }
    do {
        color = pick(NUM_FISH_COLORS);
    } while (!first && color == v->color);
    v->species = species;
    v->color = color;
    double base_size = (species == 3 || species == 7 || species == 9) ? 1.25 : 1.45;
    if (species == 8)
        base_size = 1.32;
    v->size = base_size + pick(31) * .01;
    v->target_speed = (pick(2001) - 1000) * .000002 / CALM;
}

static double visitor_span(int departing, double inner_ratio) {
    if (departing)
        return W / 2.0 + 50.0 + fmax(0.0, (W - (double)REF_W) * 0.02);
    return inner_ratio * W;
}

// Vary the reach of the next turn at mid-tank. Some fish circle back,
// others depart off-screen and may rest before a fresh visitor swims in.
static void visit_route(Route *r, int id, double p, int solo_limit) {
    Visitor *v = &visitors[id];
    double lateral = sin(heading_phase(*r, p));
    if (v->inner_ratio == 0) {
        new_visitor(id, 1);
        v->prior_departing = v->departing = pick(2);
        v->prior_inner_ratio = v->inner_ratio = (145 + pick(50)) / (double)REF_W;
    }
    if (!v->absent && v->outside && fabs(lateral) < .025) {
        v->prior_departing = v->departing;
        v->prior_inner_ratio = v->inner_ratio;
        v->departing = pick(2);
        if (!v->departing)
            v->inner_ratio = (145 + pick(50)) / (double)REF_W;
        v->outside = 0;
    }
    if (!v->absent && !v->outside && fabs(lateral) > .985) {
        v->outside = 1;
        if (v->departing) {
            int vis = visible_solo_count(solo_limit);
            int want = target_solo_count(solo_limit);
            if (vis > want) {
                v->absent = 30 * (10 + pick(32));
            } else if (vis == want && pick(3) == 0) {
                v->absent = 30 * (4 + pick(14));
            } else {
                new_visitor(id, 0);
            }
        }
    }
    r->x = W / 2.0;
    double prior = visitor_span(v->prior_departing, v->prior_inner_ratio);
    double span = visitor_span(v->departing, v->inner_ratio);
    double blend = v->outside ? 1 : fmin(1, fabs(lateral) * 2);
    r->rx = prior + (span - prior) * blend;
    r->size = v->size;
}

static void refresh_shoal(int s, int max_count, int first) {
    Shoal *sh = &shoals[s];
    int other = shoals[1 - s].color;
    int color;
    do {
        color = pick(NUM_FISH_COLORS);
    } while ((!first && color == sh->color) || color == other);
    sh->color = color;
    int min_c = max_count >= 5 ? max_count / 2 : (max_count > 0 ? 1 : 0);
    if (max_count > min_c)
        sh->count = min_c + pick((unsigned)(max_count - min_c + 1));
    else
        sh->count = max_count;
    sh->y_ref = s == 0 ? 112.0 + pick(34) : 68.0 + pick(32);
}

// Reaches far enough that the first and last rows are out of sight too.
static double shoal_span(int departing, double inner_ratio) {
    if (departing)
        return (W / 2.0 + 75.0) / 0.85;
    return inner_ratio * W;
}

// Phase of the middle row, which decides when the whole shoal has left.
static double shoal_phase(int s, int max_count) {
    int rows = max_count > 0 ? (max_count - 1) / 3 : 0;
    return s ? 2.8 + .075 * rows : .07 * rows;
}

static double update_shoal(int s, double p, double offset, int max_count) {
    Shoal *sh = &shoals[s];
    if (sh->inner_ratio == 0) {
        refresh_shoal(s, max_count, 1);
        sh->prior_departing = sh->departing = pick(2);
        sh->prior_inner_ratio = sh->inner_ratio = (105 + pick(45)) / (double)REF_W;
    }
    Route center = {2, 2, W / 2.0, sh->y_ref, 100, 22, offset + shoal_phase(s, max_count), 1.0};
    double lateral = sin(heading_phase(center, p));
    if (!sh->absent && sh->outside && fabs(lateral) < .035) {
        sh->prior_departing = sh->departing;
        sh->prior_inner_ratio = sh->inner_ratio;
        sh->departing = pick(2);
        if (!sh->departing)
            sh->inner_ratio = (105 + pick(45)) / (double)REF_W;
        sh->outside = 0;
    }
    if (!sh->absent && !sh->outside && fabs(lateral) > .998) {
        sh->outside = 1;
        if (sh->departing) {
            if (crowd_level < 0.55 || pick(3) != 0) {
                int base_wait = crowd_level < 0.55 ? 14 : 6;
                sh->absent = 30 * (base_wait + pick(28));
            } else {
                refresh_shoal(s, max_count, 0);
            }
        }
    }
    double prior = shoal_span(sh->prior_departing, sh->prior_inner_ratio);
    double span = shoal_span(sh->departing, sh->inner_ratio);
    double blend = sh->outside ? 1 : fmin(1, fabs(lateral) * 2);
    return prior + (span - prior) * blend;
}

static double smoothstep(double t) {
    if (t <= 0)
        return 0;
    if (t >= 1)
        return 1;
    return t * t * (3 - 2 * t);
}

static void init_sides(int limit) {
    for (int k = 0; k < MAX_SIDES; k++) {
        SideState *st = &sides[k];
        int color = pick(8);
        if (k > 0 && color == sides[k - 1].color)
            color = (color + 1 + pick(7)) % 8;
        st->color = color;
        st->kind = (k + 2) % 3;
        st->x_shift = (double)(pick(57) - 28);
        if (k < limit && (k < 2 || pick(3) != 0)) {
            // Drift in from the top, one after another.
            st->state = 3;
            st->climb = 1 + pick(150) * .01;
            st->lift = 1.0;
        } else {
            st->state = 2;
            st->climb = st->lift = 1.0;
            st->timer = 30 * (6 + pick(28));
        }
    }
}

static void scare_sides(int limit) {
    for (int k = 0; k < limit && k < MAX_SIDES; k++)
        if (sides[k].state == 0 || sides[k].state == 3)
            sides[k].state = 1;
}

static void park_sides(void) {
    for (int k = 0; k < MAX_SIDES; k++) {
        sides[k].state = 2;
        sides[k].climb = sides[k].lift = 1.0;
        sides[k].timer = 60 + pick(240);
    }
}

static void tick_sides(int limit, int panic, int feeding) {
    const int glide = panic ? 45 : 120;
    for (int k = 0; k < MAX_SIDES; k++) {
        SideState *st = &sides[k];
        if (k >= limit) {
            st->state = 2;
            st->climb = st->lift = 1.0;
            continue;
        }
        if (feeding && side_is_fish(st->kind))
            continue;
        if (st->state == 2 && panic) {
            st->lift = 1.0;
            continue;
        }
        if (st->timer > 0)
            st->timer--;
        switch (st->state) {
        case 0: // present
            st->lift = 0.0;
            if (st->timer <= 0) {
                st->state = 1;
            }
            break;
        case 1: // ascending out of view
            st->climb += 1.0 / glide;
            st->lift = smoothstep(st->climb);
            if (st->climb >= 1) {
                st->state = 2;
                st->climb = 1.0;
                int base_wait = crowd_level < 0.55 ? 14 : 7;
                st->timer = 30 * (base_wait + pick(30));
            }
            break;
        case 2: // resting off-screen above surface
            st->lift = 1.0;
            if (st->timer <= 0) {
                int next;
                do {
                    next = pick(8);
                } while (next == st->color);
                st->color = next;
                st->kind = pick(3);
                st->x_shift = (double)(pick(57) - 28);
                st->state = 3;
            }
            break;
        case 3: // descending into tank
            st->climb -= 1.0 / 120;
            st->lift = smoothstep(st->climb);
            if (st->climb <= 0) {
                st->state = 0;
                st->climb = 0.0;
                st->timer = 30 * (25 + pick(65));
            }
            break;
        }
    }
}
