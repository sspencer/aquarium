// Keep one flake per swimmer slot so exported frames can be rendered out of order.
enum { LAST_BITE = 150, RETURN_TIME = 90, DIGEST_TIME = 240 };
typedef struct {
    int drop, bite, dir;
    double x, y;
} Flake;
static Flake flakes[COUNT];

#ifdef LIVE
static int meal_age = -1, meal_wait, last_bite, digestion;
static double tick_meal(void) {
    if (meal_age >= 0) {
        if (++meal_age >= last_bite + RETURN_TIME) {
            meal_age = -1;
            digestion = DIGEST_TIME;
            meal_wait = 30 * (50 + pick(71));
        }
    } else if (meal_wait)
        meal_wait--;
    return digestion ? 1 - .6 * digestion-- / DIGEST_TIME : 1;
}
#else
static int meal_start;
// Spread the speed lost during digestion over the entire loop.
static double cruise_offset(int n) {
    double t = fmin(1, fmax(0, (double)(n - meal_start - LAST_BITE) / DIGEST_TIME));
    return .3 * tau * DIGEST_TIME / FRAMES * ((double)n / FRAMES - t * (2 - t));
}
#endif

static int eats_flakes(const Swimmer *s) {
    if (s->route.type < TURTLE)
        return 1;
    if (s->route.type == TURTLE)
        return 0;
#ifdef LIVE
    return side_is_fish(sides[s->id].kind);
#else
    return side_is_fish(s->route.type == SIDE_RIGHT);
#endif
}

static Point flake_position(Flake f, int age) {
    double t = (double)(age - f.drop) / (f.bite - f.drop);
    return (Point){W * f.x + 5 * sin(t * tau), water_h() * f.y * t};
}

static int drop_food(Swimmer *list) {
    int last = 0;
    for (int i = 0; i < COUNT; i++) {
        flakes[i] = (Flake){0};
#ifdef LIVE
        if (!active_slot[i])
            continue;
#endif
        if (!eats_flakes(&list[i]))
            continue;
        int bite = LAST_BITE - vary(5100 + i, 51);
        double x = .12 + .001 * vary(5200 + i, 761);
        flakes[i] = (Flake){vary(5300 + i, 30), bite, x * W > list[i].pos.x ? 1 : -1,
                            x, .12 + .001 * vary(5400 + i, 211)};
        if (bite > last)
            last = bite;
    }
    return last;
}

static void feed_swimmers(Swimmer *list, int age) {
    for (int i = 0; i < COUNT; i++) {
        Flake f = flakes[i];
        if (!f.bite || age < f.drop || age >= f.bite + RETURN_TIME)
            continue;
        Swimmer *s = &list[i];
        Point target = flake_position(f, f.bite);
        if (s->route.type < TURTLE)
            target.x -= f.dir * .46 * fish_width(s->route.type, s->id) * s->route.size * (1.15 - .30 * s->depth);
        else
            target.y -= 3;
        double t = age <= f.bite ? ramp(age, f.drop, f.bite) : 1 - ramp(age, f.bite, f.bite + RETURN_TIME);
        // Give the feeding turn priority over a lingering game or story pose.
        s->pose.on = 0;
        s->pitch = .25 * sin(t * tau / 2) * (age < f.bite ? -1 : 1);
        s->pos.x = mixd(s->pos.x, target.x, t);
        s->pos.y = mixd(s->pos.y, target.y, t);
        s->rush_dir = age <= f.bite ? f.dir : -f.dir;
    }
}

static void draw_food(int n) {
#ifdef LIVE
    (void)n;
    int age = meal_age;
#else
    int age = n - meal_start;
#endif
    for (int i = 0; i < COUNT; i++) {
        Flake f = flakes[i];
        if (age >= f.drop && age < f.bite) {
            Point pt = flake_position(f, age);
            box(pt.x, pt.y, 3, 2, 0xed8039);
            dot(pt.x, pt.y, 0xffdc80);
        }
    }
}
