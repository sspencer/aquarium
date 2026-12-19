// The live tank uses a separate clock for each route. Keep the silhouette,
// size and palette fixed until the last pixel has cleared the glass.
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
static const Color colors[][6] = {
    {INK,0x82154b,0xff3469,0xff8962,0xffefaf,0xffffff},
    {INK,0x103987,0x1779e8,0x35e5ff,0xf7fbff,0xffffff},
    {INK,0x963f10,0xe88915,0xffd630,0xffffb7,0xffffff},
    {INK,0x3c217e,0x9054ed,0xff85cf,0xffeccb,0xffffff},
    {INK,0x005055,0x00b389,0x90f778,0xfff4d6,0xffffff},
    {INK,0x90332e,0xff583c,0xffad53,0xfffaf0,0xffffff}
};

enum {
    SCHOOL = 9,
    SCHOOL2 = 6,
    MAX_SIDES = 6,
    INDIVIDUALS = 24,
    MAX_CREATURES = 1 + 1 + MAX_SIDES + SCHOOL + SCHOOL2 + INDIVIDUALS
};
typedef struct {
    int species, color, outside, departing, prior_departing;
    double inner_ratio, prior_inner_ratio, size, target_speed;
} Visitor;
static Visitor visitors[INDIVIDUALS];
static const int species_pool[] = {0,1,3,4,5,6,7};

enum { CREATURES_AUTO = 0, CREATURES_DELTA = 1, CREATURES_EXACT = 2 };
static int creature_mode = CREATURES_AUTO;
static int creature_arg = 0;

typedef struct {
    int crab, turtle, sides, school1, school2, solo, total;
} Population;

static Population plan_population(int w, int h, int mode, int arg) {
    (void)h;
    int auto_solo = 7 + (w - REF_W) / 110;
    if (auto_solo < 6)
        auto_solo = 6;
    if (auto_solo > 11)
        auto_solo = 11;
    int auto_sides = w >= 820 ? 4 : w >= 620 ? 3 : 2;
    int auto_total = 1 + 1 + auto_sides + SCHOOL + SCHOOL2 + auto_solo;

    int target = auto_total;
    if (mode == CREATURES_DELTA)
        target = auto_total + arg;
    else if (mode == CREATURES_EXACT)
        target = arg;
    if (target < 0)
        target = 0;
    if (target > MAX_CREATURES)
        target = MAX_CREATURES;

    Population pop = {1, 1, auto_sides, SCHOOL, SCHOOL2, auto_solo, auto_total};
    if (target > auto_total) {
        int extra = target - auto_total;
        for (int k = 1; k <= extra; k++) {
            if (k % 4 == 0 && pop.sides < MAX_SIDES)
                pop.sides++;
            else if (pop.solo < INDIVIDUALS)
                pop.solo++;
            else if (pop.sides < MAX_SIDES)
                pop.sides++;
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
    pop.total = pop.crab + pop.turtle + pop.sides + pop.school1 + pop.school2 + pop.solo;
    return pop;
}

static Population current_population(void) {
    return plan_population(W, H, creature_mode, creature_arg);
}

static void new_visitor(int id, int first) {
    Visitor *v = &visitors[id];
    int species, color;
    do {
        species = species_pool[pick(sizeof species_pool / sizeof *species_pool)];
    } while (!first && species == v->species);
    do {
        color = pick(sizeof colors / sizeof *colors);
    } while (!first && color == v->color);
    v->species = species;
    v->color = color;
    v->size = (species == 3 || species == 7 ? 1.25 : 1.45) + pick(31)*.01;
    v->target_speed = (pick(2001)-1000)*.000002;
}

static double visitor_span(int departing, double inner_ratio) {
    if (departing)
        return W / 2.0 + 50.0 + fmax(0.0, (W - (double)REF_W) * 0.02);
    return inner_ratio * W;
}

// Vary the reach of the next turn at mid-tank. Some fish circle back,
// others depart. A replacement enters from the side its predecessor left.
static void visit_route(Route *r, int id, double p) {
    Visitor *v = &visitors[id];
    double lateral = sin(heading_phase(*r,p));
    if (v->inner_ratio == 0) {
        new_visitor(id, 1);
        v->prior_departing = v->departing = pick(2);
        v->prior_inner_ratio = v->inner_ratio = (145 + pick(50)) / (double)REF_W;
    }
    if (v->outside && fabs(lateral)<.025) {
        v->prior_departing = v->departing;
        v->prior_inner_ratio = v->inner_ratio;
        v->departing = pick(2);
        if (!v->departing)
            v->inner_ratio = (145 + pick(50)) / (double)REF_W;
        v->outside = 0;
    }
    if (!v->outside && fabs(lateral)>.985) {
        if (v->departing)
            new_visitor(id, 0);
        v->outside = 1;
    }
    r->x = W / 2.0;
    double prior = visitor_span(v->prior_departing, v->prior_inner_ratio);
    double span = visitor_span(v->departing, v->inner_ratio);
    double blend = v->outside ? 1 : fmin(1, fabs(lateral)*2);
    r->rx = prior + (span - prior)*blend;
    r->size = v->size;
}
