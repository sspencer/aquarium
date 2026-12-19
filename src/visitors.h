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

enum { SCHOOL = 9, INDIVIDUALS = 5 };
typedef struct {
    int species, color, outside;
    double span, prior_span, size, target_speed;
} Visitor;
static Visitor visitors[INDIVIDUALS];
static const int species_pool[] = {0,1,3,4,5,6,7};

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

// Vary the reach of the next turn at mid-tank. Some fish circle back,
// others depart. A replacement enters from the side its predecessor left.
static void visit_route(Route *r, int id, double p) {
    Visitor *v = &visitors[id];
    double lateral = sin(heading_phase(*r,p));
    if (v->span == 0) {
        new_visitor(id, 1);
        v->prior_span = v->span = pick(2) ? 290 : 175;
    }
    if (v->outside && fabs(lateral)<.025) {
        v->prior_span = v->span;
        v->span = pick(3) ? 290 : 145 + pick(50);
        v->outside = 0;
    }
    if (!v->outside && fabs(lateral)>.985) {
        if (v->span==290)
            new_visitor(id, 0);
        v->outside = 1;
    }
    r->x = W/2;
    double blend = v->outside ? 1 : fmin(1, fabs(lateral)*2);
    r->rx = v->prior_span + (v->span - v->prior_span)*blend;
    r->size = v->size;
}
