// One flake per free-swimming fish. Plan the intercept once so that a still
// and the same frame of a movie have identical bites, even out of order.
enum { LAST_BITE = 120, RETURN_TIME = 105, DIGEST_TIME = 240 };
typedef struct {
    Point from; // Fractions of the water area, so a resize carries the fish along.
    double x, sink, phase;
    int drop, bite, dir;
} Flake;
static Flake flakes[COUNT];

#ifdef LIVE
static int meal_age = -1, meal_wait, last_bite, digestion;

static double tick_meal(void) {
    if (meal_age >= 0) {
        if (++meal_age >= last_bite + RETURN_TIME) {
            meal_age = -1;
            meal_wait = 30 * (50 + pick(71));
            digestion = DIGEST_TIME;
        }
    } else if (meal_wait > 0) {
        meal_wait--;
    }
    double pace = 1.16 - .46 * ease(digestion / (double)DIGEST_TIME);
    if (digestion > 0)
        digestion--;
    return pace;
}

static int food_age(int n) {
    (void)n;
    return meal_age;
}
#else
static int meal_start;
static int food_age(int n) {
    return n - meal_start;
}

// Keep exactly one loop of travel. Slower route progress during the rush and
// digestion leaves room for faster cruising without a jump at the loop seam.
static double cruise_offset(int n) {
    int age = food_age(n);
    double rush = fmin(LAST_BITE, fmax(0, age));
    double rest = fmin(DIGEST_TIME, fmax(0, age - LAST_BITE));
    double extra = (.6 * LAST_BITE + .15 * DIGEST_TIME) / (FRAMES - LAST_BITE - DIGEST_TIME);
    return (extra * (n - rush - rest) - .6 * rush - .15 * rest) * tau / FRAMES;
}
#endif

static Point flake_position(Flake f, int age) {
    double t = age - f.drop;
    double sway = 7 * sin(.067 * t + f.phase) + 4 * sin(.12 * t + 2 * f.phase);
    return (Point){W * f.x + sway, water_y(f.sink * t)};
}

static int eats_flakes(const Swimmer *fish) {
    if (fish->route.type < TURTLE)
        return 1;
    if (fish->route.type == TURTLE)
        return 0;
#ifdef LIVE
    return side_is_fish(sides[fish->id].kind) && sides[fish->id].lift < 1;
#else
    return side_is_fish(fish->route.type == SIDE_RIGHT);
#endif
}

static int drop_food(const Swimmer *list) {
    memset(flakes, 0, sizeof flakes);
    double center = .36 + .01 * pick(29);
    int count = 0, end = 0;
    for (int i = 0; i < COUNT; i++) {
        const Swimmer *fish = &list[i];
        if (!eats_flakes(fish))
            continue;
#ifdef LIVE
        if (!active_slot[i])
            continue;
#endif
        Flake *f = &flakes[i];
        f->from = (Point){fish->pos.x / W, fish->pos.y / water_h()};
        // Spread out the mouths, even when the entire school arrives together.
        f->x = center + .46 * (fmod(.5 + count * .618034, 1) - .5);
        f->sink = .68 + .01 * pick(49);
        f->phase = pick(628) * .01;
        f->drop = count++ ? pick(26) : 0;
        f->dir = f->x > f->from.x ? 1 : -1;
        double distance = hypot(f->x - f->from.x, .45 * (.2 - f->from.y));
        f->bite = fmin(LAST_BITE, 38 + pick(24) + 88 * distance + f->drop / 2);
        if (f->bite > end)
            end = f->bite;
    }
    return end;
}

static void feed_swimmers(Swimmer *list, int age) {
    if (age < 0 || age >= LAST_BITE + RETURN_TIME)
        return;
    for (int i = 0; i < COUNT; i++) {
        Flake f = flakes[i];
        if (!f.bite || age >= f.bite + RETURN_TIME)
            continue;
        Swimmer *fish = &list[i];
        // Feeding takes priority over a lingering story or game pose.
        fish->pose.on = 0;
        Point from = {W * f.from.x, water_h() * f.from.y};
        Point bite = flake_position(f, f.bite);
        if (fish->route.type < TURTLE) {
            double width = fish_width(fish->route.type, fish->id) * fish->route.size *
                           (1.15 - .30 * fish->depth);
            bite.x -= f.dir * .46 * width;
        } else {
            bite.y -= 3; // Mouth of a front-facing fish.
        }
        int returning = age > f.bite;
        Point home = returning ? fish->pos : from;
        double t = returning ? 1 - ease((age - f.bite) / (double)RETURN_TIME)
                             : ease(age / (double)f.bite);
        fish->pos.x = home.x + t * (bite.x - home.x);
        fish->pos.y = home.y + t * (bite.y - home.y);
        // Turn through a narrow profile just after the bite.
        int back = home.x > bite.x ? 1 : -1;
        double turn = ease((age - f.bite) / 9.);
        fish->rush_dir = f.dir + (back - f.dir) * turn;
        fish->pitch = (returning ? 1 : -1) * (home.y - bite.y) / (16 + fabs(home.x - bite.x)) *
                      fmin(1, 5 * (1 - t));
    }
}

static void draw_food(int n) {
    int age = food_age(n);
    if (age < 0 || age >= LAST_BITE + 7)
        return;
    for (int i = 0; i < COUNT; i++) {
        Flake f = flakes[i];
        if (!f.bite || age < f.drop || age >= f.bite + 7)
            continue;
        Point pos = flake_position(f, age < f.bite ? age : f.bite);
        int x = lround(pos.x), y = lround(pos.y);
        if (age < f.bite) {
            int tilt = sin(age * .15 + f.phase) > 0 ? 1 : -1;
            oval(x, y, 3, 2, 0x713323);
            box(x - 2, y - 1, 5, 2, i % 2 ? 0xff9638 : 0xff6947);
            box(x - 1 + tilt, y - 1, 2, 1, 0xffef96);
            dot(x - tilt, y + 1, 0xffac44);
        } else {
            int r = age - f.bite;
            dot(x - r, y - r / 2, 0xffcd61);
            dot(x + r, y - r, 0xffef96);
            dot(x, y + r, 0xff9638);
        }
    }
}
