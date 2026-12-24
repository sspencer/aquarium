// One flake per free-swimming fish. Plan the intercept once so that a still
// and the same frame of a movie have identical bites, even out of order.
Flake flakes[COUNT];

#ifdef LIVE
int meal_age = -1, digestion;
static int meal_wait, last_bite, feast_end;

// Everyone eats at a feast. Between pinches only the fish that are after a flake stop cruising.
int feasting(void) {
    return meal_age >= 0 && meal_age < feast_end;
}
int dining(int i) {
    return meal_age >= 0 && flakes[i].bite && meal_age < flakes[i].bite + RETURN_TIME;
}

static double tick_meal(void) {
    if (meal_age >= 0) {
        if (++meal_age == feast_end)
            digestion = DIGEST_TIME;
        if (meal_age >= last_bite + RETURN_TIME) {
            meal_age = -1;
            last_bite = feast_end = 0;
            meal_wait = 30 * (50 + pick(71));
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
int meal_start;
static int food_age(int n) {
    return n - meal_start;
}

// Keep exactly one loop of travel. Slower route progress during the rush and
// digestion leaves room for faster cruising without a jump at the loop seam.
double cruise_offset(int n) {
    int age = food_age(n);
    double rush = fmin(LAST_BITE, fmax(0, age));
    double rest = fmin(DIGEST_TIME, fmax(0, age - LAST_BITE));
    double extra = (.6 * LAST_BITE + .15 * DIGEST_TIME) / (FRAMES - LAST_BITE - DIGEST_TIME);
    return (extra * (n - rush - rest) - .6 * rush - .15 * rest) * tau / FRAMES;
}
#endif

Point flake_position(Flake f, int age) {
    double t = age - f.drop;
    double sway = 7 * sin(.067 * t + f.phase) + 4 * sin(.12 * t + 2 * f.phase);
    return (Point){W * f.x + sway, water_y(f.sink * t)};
}

int eats_flakes(const Swimmer *fish) {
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

// Drop the count-th flake of a handful for fish i, age frames into the meal.
// Returns when it will be eaten.
static int drop_flake(const Swimmer *fish, int i, double center, int count, int age) {
    Flake *f = &flakes[i];
    f->from = (Point){fish->pos.x / W, fish->pos.y / water_h()};
    // Spread out the mouths, even when the entire school arrives together.
    f->x = center + .46 * (fmod(.5 + count * .618034, 1) - .5);
    f->sink = .68 + .01 * pick(49);
    f->phase = pick(628) * .01;
    int wait = count ? pick(26) : 0;
    f->dir = f->x > f->from.x ? 1 : -1;
    double distance = hypot(f->x - f->from.x, .45 * (.2 - f->from.y));
    f->start = age;
    f->drop = age + wait;
    f->bite = age + (int)fmin(LAST_BITE, 38 + pick(24) + 88 * distance + wait / 2);
    return f->bite;
}

static int hungry(const Swimmer *fish, int i, int age) {
#ifdef LIVE
    // The cast keeps acting, and nobody drops a flake they are already chasing.
    if (!active_slot[i] || on_crew(i) || (flakes[i].bite && age < flakes[i].bite + 9))
        return 0;
#else
    (void)i;
    (void)age;
#endif
    return eats_flakes(fish);
}

static int drop_food(const Swimmer *list, int age) {
    double center = .36 + .01 * pick(29);
    int count = 0, end = 0;
    for (int i = 0; i < COUNT; i++)
        if (hungry(&list[i], i, age))
            end = fmax(end, drop_flake(&list[i], i, center, count++, age));
    return end;
}

#ifdef LIVE
// A few flakes for the nearest soloists. The two shoals only eat at feasts,
// because a shoal shares one route and cannot wait for a single member.
static int drop_pinch(const Swimmer *list, int age) {
    double center = .25 + .01 * pick(51);
    int end = 0;
    for (int count = 0; count < 3; count++) {
        int best = -1;
        for (int i = LIVE_SIDE_BASE; i < COUNT; i++)
            if (list[i].pos.x > 24 && list[i].pos.x < W - 24 && hungry(&list[i], i, age) &&
                (best < 0 || fabs(list[i].pos.x - W * center) < fabs(list[best].pos.x - W * center)))
                best = i;
        if (best < 0)
            break;
        end = fmax(end, drop_flake(&list[best], best, center, count, age));
    }
    return end;
}

// Scheduled feedings and both feeding keys. Returns 0 if nobody took a flake.
static int serve(const Swimmer *list, int feast) {
    int age = meal_age < 0 ? 0 : meal_age;
    if (meal_age < 0)
        memset(flakes, 0, sizeof flakes);
    int end = feast ? drop_food(list, age) : drop_pinch(list, age);
    if (!end)
        return 0;
    meal_age = age;
    if (end > last_bite)
        last_bite = end;
    if (feast)
        feast_end = end + RETURN_TIME;
    return 1;
}
#endif

static void feed_swimmers(Swimmer *list, int age) {
    if (age < 0)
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
                             : ease((age - f.start) / (double)(f.bite - f.start));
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
    if (age < 0)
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
