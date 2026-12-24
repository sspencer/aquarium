#include <assert.h>
#ifdef AQUARIUM_SPLIT
#include <SDL3/SDL.h>
#include "../src/aquarium.h"
int dismiss(const SDL_Event *event, int saver, Uint64 elapsed);
#else
#define main aquarium_main
#include "../src/aquarium.c"
#undef main
#endif

static void check_canvas_sizes(void) {
    static const int displays[][2] = {
        {1920, 1080}, {2560, 1440}, {3840, 2160}, {2560, 1080}, {3440, 1440}, {3840, 1080},
        {5120, 1440}, {1920, 515},  {1920, 480},  {1920, 1200}, {1600, 1200}, {1080, 1920},
    };
    int cw, ch;
    canvas_size(0, 0, &cw, &ch);
    assert(cw == REF_W && ch == REF_H);
    canvas_size(1920, 1080, &cw, &ch);
    assert(cw == 640 && ch == 360);
    canvas_size(6016, 3384, &cw, &ch);
    assert(cw == 752 && ch == 423);
    canvas_size(3440, 1440, &cw, &ch);
    assert(cw == 860 && ch == 360);
    canvas_size(3840, 1080, &cw, &ch);
    assert(cw == 1280 && ch == 360);
    canvas_size(1080, 1920, &cw, &ch);
    assert(cw == 360 && ch == 640);
    for (size_t i = 0; i < sizeof displays / sizeof *displays; i++) {
        int ow = displays[i][0], oh = displays[i][1];
        canvas_size(ow, oh, &cw, &ch);
        assert(cw >= 160 && cw <= 1920 && ch >= 160 && ch <= 1920);
        double want = (double)ow / oh, got = (double)cw / ch;
        assert(fabs(want - got) / want < 0.02);
    }
    canvas_size(300, 150, &cw, &ch);
    assert(cw >= 160 && ch >= 160);
    canvas_size(11520, 2160, &cw, &ch);
    assert(cw <= 1920 && ch <= 1920);
}

static void check_creatures_cli(void) {
    int mode = 0, arg = 0;
    assert(parse_creatures("+6", &mode, &arg) && mode == CREATURES_DELTA && arg == 6);
    assert(parse_creatures("-4", &mode, &arg) && mode == CREATURES_DELTA && arg == -4);
    assert(parse_creatures("+0", &mode, &arg) && mode == CREATURES_DELTA && arg == 0);
    assert(parse_creatures("20", &mode, &arg) && mode == CREATURES_EXACT && arg == 20);
    assert(parse_creatures("0", &mode, &arg) && mode == CREATURES_EXACT && arg == 0);
    assert(!parse_creatures("", &mode, &arg));
    assert(!parse_creatures("+", &mode, &arg));
    assert(!parse_creatures("-", &mode, &arg));
    assert(!parse_creatures("abc", &mode, &arg));
    assert(!parse_creatures("12x", &mode, &arg));
    assert(!parse_creatures(" 5", &mode, &arg));

    Population base_std = plan_population(480, 270, CREATURES_AUTO, 0);
    Population base_wide = plan_population(960, 240, CREATURES_AUTO, 0);
    assert(base_wide.total > base_std.total);
    assert(base_wide.solo > base_std.solo);
    Population tall = plan_population(480, 540, CREATURES_AUTO, 0);
    assert(tall.solo > base_std.solo && tall.school1 > base_std.school1);

    Population bumped = plan_population(480, 270, CREATURES_DELTA, 6);
    assert(bumped.total == base_std.total + 6);
    assert(bumped.solo > base_std.solo);

    Population trimmed = plan_population(480, 270, CREATURES_DELTA, -4);
    assert(trimmed.total == base_std.total - 4);
    assert(trimmed.solo < base_std.solo);

    Population exact = plan_population(960, 240, CREATURES_EXACT, 12);
    assert(exact.total == 12 && exact.solo > 0 && exact.crab == 1);

    Population zero = plan_population(480, 270, CREATURES_EXACT, 0);
    assert(zero.total == 0 && zero.crab == 0);

    Population huge = plan_population(960, 240, CREATURES_DELTA, 500);
    assert(huge.total == MAX_CREATURES);
}

static void check_live_sprites(void) {
    static const struct {
        const char **rows;
        int w, h;
    } extra[] = {
        {butterfly, 18, 14}, {wrasse, 26, 9}, {idol, 21, 18}, {anthias, 24, 12}, {trigger, 22, 14},
    };
    for (size_t k = 0; k < sizeof extra / sizeof *extra; k++) {
        int rows = 0;
        while (extra[k].rows[rows]) {
            assert(strlen(extra[k].rows[rows]) <= (size_t)extra[k].w);
            rows++;
        }
        assert(rows == extra[k].h);
    }
}

static unsigned backdrop_hash(int w, int h) {
    assert(resize_canvas(w, h));
    seed = scene.seed;
    scenery();
    unsigned hash = 2166136261u;
    for (size_t i = 0; i < frame_bytes(); i++)
        hash = (hash ^ backdrop[i]) * 16777619u;
    return hash;
}

// Runs differ from each other, but resizing keeps the layout of the current one.
static void check_scenes(void) {
    unsigned last = 0;
    for (int run = 0; run < 12; run++) {
        seed = 1000 + run;
        new_scene();
        const double sites[] = {scene.chest, scene.eels, scene.relic[0], scene.relic[1]};
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < i; j++)
                assert(!sites[i] || !sites[j] || fabs(sites[i] - sites[j]) > .1);
        assert(scene.kind[0] != scene.kind[1]);
        unsigned wide = backdrop_hash(752, 423);
        backdrop_hash(360, 640);
        frame(run);
        assert(backdrop_hash(752, 423) == wide && wide != last);
        last = wide;
        giant.timer = 0;
        giant.kind = run % 3;
        giant.dir = run % 2 ? 1 : -1;
        giant.x = W * run / 11.;
        giant.y = water_y(110);
        frame(run * 149);
    }
    // A visitor crosses at a crawl, leaves and rests.
    int crossing = 0;
    while (!giant.timer) {
        double x = giant.x;
        tick_quiet(0, 0);
        assert(fabs(giant.x - x) < 1);
        crossing++;
    }
    assert(crossing < 30 * 120 && overcast == 0);
}

// A school gathers from wherever its fish were, then swims as one without piling up.
static void check_flock(void) {
    int tick = 0;
    apex_timer = 1 << 20;
    while (tick < 450)
        live_paths(tick++ % FRAMES);
    Game *g = &games[0];
    dismiss_cast();
    *g = (Game){.kind = FLOCK, .length = 750};
    g->n = casting_call(g->who, MAX_FLOCK, 1);
    assert(g->n >= 4);
    double aligned = 0, spread = 0, nearest = 0;
    int samples = 0;
    while (g->length) {
        live_paths(tick++ % FRAMES);
        if (g->t < 250)
            continue;
        double cx = 0, cy = 0, ux = 0, uy = 0, closest = W;
        for (int k = 0; k < g->n; k++) {
            const Puppet *q = &puppets[g->who[k]];
            assert(q->x > 0 && q->x < W && q->y > 0 && q->y < floor_y(236));
            double v = fmax(.01, hypot(q->vx, q->vy));
            cx += q->x / g->n;
            cy += q->y / g->n;
            ux += q->vx / v / g->n;
            uy += q->vy / v / g->n;
            for (int j = 0; j < k; j++)
                closest = fmin(closest, range(g->who[j], q->x, q->y));
        }
        for (int k = 0; k < g->n; k++)
            spread += range(g->who[k], cx, cy) / g->n;
        aligned += hypot(ux, uy);
        nearest += closest;
        samples++;
    }
    assert(samples > 400);
    assert(aligned / samples > .9 && spread / samples < 80 && nearest / samples > 18);
    // The checks after this one start at frame zero of a cycle.
    while (tick % FRAMES)
        live_paths(tick++ % FRAMES);
}

static void check_attacks(void) {
    int tick = 0, chased = 0, hidden = 0;
    // Exercise opposite directions and both outcomes regardless of earlier draws.
    for (int visit = 0; visit < 2; visit++) {
        // Give the reef time to repopulate between attacks.
        for (int wait = 0; wait < 450 || meal_age >= 0 || apex_state != APEX_IDLE; wait++) {
            if (apex_state == APEX_IDLE)
                apex_timer = 1 << 20; // No scheduled visit just before this one.
            else
                wait = 0;
            live_paths(tick++ % FRAMES);
        }
        seed = visit ? 13 : 2;
        start_apex_shark(current_population());
        int visible = 0, approach = 0, scatter = 0;
        while (apex_state != APEX_IDLE) {
            live_paths(tick++ % FRAMES);
            assert(meal_age < 0);
            if (!apex_shark.d)
                continue;
            if (apex_state == APEX_APPROACH || apex_state == APEX_SCATTER) {
                for (int i = 0; i < COUNT; i++) {
                    Swimmer fish = paths[(tick - 1) % FRAMES][i];
                    if (!active_slot[i] || fish.route.type >= TURTLE ||
                        fish.pos.x < 0 || fish.pos.x >= W)
                        continue;
                    if (apex_state == APEX_APPROACH && shark_reach() > 24) {
                        assert(!fish.rush_dir);
                        approach++;
                    }
                    if (fish.rush_dir && shark_reach() > .20 * W)
                        scatter++;
                }
                continue;
            }
            for (int i = 0; i < COUNT; i++)
                if (active_slot[i]) {
                    assert(i < pursuers);
                    Swimmer fish = paths[(tick - 1) % FRAMES][i];
                    assert(fish.rush_dir == apex_dir);
                    assert((apex_x - fish.pos.x) * apex_dir > 100);
                    visible++;
                }
        }
        assert(approach && scatter);
        if (pursuers) {
            assert(visible > 0);
            chased++;
        } else {
            assert(!visible);
            hidden++;
        }
    }
    assert(chased && hidden);
    // The resize simulation below picks up at frame zero of the next cycle.
    while (tick % FRAMES)
        live_paths(tick++ % FRAMES);
}

static int diners(void) {
    int n = 0;
    for (int i = 0; i < COUNT; i++)
        n += dining(i);
    return n;
}

// The keys feed, school and call the shark, whatever else is going on.
static void check_keys(void) {
    static int tick;
    static Point was[COUNT];
    int start = tick;
    #define STEP() (live_paths(tick % FRAMES), tick++)
    while (tick < start + 600 || meal_age >= 0 || show.on || apex_state != APEX_IDLE)
        STEP();
    apex_timer = 1 << 20;
    tank_key(SDLK_SPACE);
    STEP();
    int first = diners();
    assert(first > 0 && first <= 3 && !feasting());
    tank_key(SDLK_SPACE);
    STEP();
    assert(diners() >= first && diners() <= 6); // In a sparse tank everyone may be busy.
    // Snacking all day neither stops the tank nor makes anyone jump.
    int bites = 0;
    double travel = 0;
    for (int t = 0; t < 900; t++) {
        for (int i = 0; i < COUNT; i++)
            was[i] = paths[(tick + FRAMES - 1) % FRAMES][i].pos;
        if (t % 20 == 0)
            tank_key(SDLK_SPACE);
        STEP();
        for (int i = 0; i < COUNT; i++) {
            Point at = paths[(tick - 1) % FRAMES][i].pos;
            bites += dining(i) && flakes[i].bite == meal_age;
            if (active_slot[i] && at.x > 8 && at.x < W - 8 && at.y > 0 &&
                was[i].x > 8 && was[i].x < W - 8 && was[i].y > 0) {
                assert(hypot(at.x - was[i].x, at.y - was[i].y) < 24);
                travel += !dining(i) ? fabs(at.x - was[i].x) : 0;
            }
        }
    }
    assert(bites > 10 && travel > 300);
    // D mid-snack turns it into a feast, which ends by itself.
    tank_key(SDLK_D);
    tank_key(SDLK_SPACE);
    STEP();
    assert(feasting() && !show.on);
    for (int i = 0; i < COUNT; i++)
        assert(dining(i) || !active_slot[i] || !eats_flakes(&paths[(tick - 1) % FRAMES][i]));
    tank_key(SDLK_B); // Waits for the feast.
    STEP();
    assert(school_called);
    while (meal_age >= 0)
        STEP();
    STEP();
    assert(!school_called && games[0].kind == FLOCK && games[0].length && games[0].n >= 4);
    // The shark breaks up the school and interrupts a story.
    int chases = 0, visits = 24;
    for (int v = 0; v < visits; v++) {
        for (int wait = 0; wait < 450 || meal_age >= 0 || (v == 0 && !show.on); wait++) {
            apex_timer = 1 << 20;
            STEP();
        }
        if (v == 1) { // A background event keeps moving behind it.
            while (!event_frame)
                STEP();
            while (meal_age >= 0)
                STEP();
        }
        frame((tick - 1) % FRAMES);
        int event = event_frame;
        tank_key(SDLK_S);
        assert(!show.on);
        STEP();
        assert(apex_state == APEX_APPROACH && !shark_called);
        assert(!event || event_frame != event);
        tank_key(SDLK_SPACE);
        tank_key(SDLK_D);
        assert(!pinches && !feast_called);
        chases += pursuers > 0;
        while (apex_state != APEX_IDLE)
            STEP();
    }
    assert(chases > 0 && chases < visits);
    // A meal is allowed to finish first.
    while (!diners()) {
        tank_key(SDLK_SPACE);
        STEP();
    }
    tank_key(SDLK_S);
    STEP();
    assert(apex_state == APEX_IDLE);
    for (int t = 0; t < LAST_BITE + RETURN_TIME + 2; t++)
        STEP();
    assert(apex_state != APEX_IDLE);
    while (apex_state != APEX_IDLE || tick % FRAMES)
        STEP();
    #undef STEP
}

int main(void) {
    check_canvas_sizes();
    check_creatures_cli();
    check_live_sprites();
    SDL_Event e = {.type = SDL_EVENT_KEY_DOWN};
    e.key.key = SDLK_A;
    assert(dismiss(&e, 1, 0) && !dismiss(&e, 0, 0));
    e.key.key = SDLK_ESCAPE;
    assert(dismiss(&e, 0, 0));
    e.type = SDL_EVENT_MOUSE_MOTION;
    e.motion.xrel = 1;
    assert(!dismiss(&e, 1, 100) && dismiss(&e, 1, 400) && !dismiss(&e, 0, 400));
    setup();
    for (int count = 0; count <= MAX_CREATURES; count++) {
        Population pop = plan_population(W, H, CREATURES_EXACT, count);
        assert(pop.total == count);
        assert(pop.pair == 0 || pop.pair == 2);
    }
    for (int hour = 0; hour <= 24; hour++) {
        dot(0, 0, 0x646464);
        set_daylight(hour);
        if (hour == 0 || hour == 24)
            assert(screen[0] == 48 && screen[2] == 90);
        if (hour == 12)
            assert(screen[1] > screen[0]);
        if (hour == 18)
            assert(screen[0] > screen[2]);
    }
    seed = 713;
    int changes = 0, color_only = 0, shoal_changes = 0, side_changes = 0, events = 0;
    int apex_frames = 0, apex_empty = 0, apex_recovered = 0;
    int flounder_peeks = 0, flounder_glances = 0;
    int min_active = COUNT, max_active = 0;
    int shown[STORIES] = {0}, stories_seen = 0, waltzes = 0, thoughts = 0, last_story = -1;
    int drops = 0, bites = 0, meals = 0;
    for (int tick = 0; tick < 36000; tick++) {
        int n = tick % FRAMES;
        // The foreground shark is too rare to wait for.
        if (tick == 9000)
            apex_timer = 0;
        Visitor old[INDIVIDUALS];
        Shoal old_shoals[2];
        SideState old_sides[MAX_SIDES];
        Flounder old_flounder = flounder;
        memcpy(old, visitors, sizeof old);
        memcpy(old_shoals, shoals, sizeof old_shoals);
        memcpy(old_sides, sides, sizeof old_sides);
        static Swimmer old_paths[COUNT];
        static unsigned char old_active[COUNT];
        int old_age = meal_age;
        int was_on = show.on;
        live_paths(n);
        // Everyone swims in from an edge; nobody pops up, vanishes, or teleports in view.
        for (int i = 0; i < COUNT; i++) {
            Point at = paths[n][i].pos, was = old_paths[i].pos;
            int here = active_slot[i] && at.x > 8 && at.x < W - 8 && at.y > 0;
            int there = old_active[i] && was.x > 8 && was.x < W - 8 && was.y > 0;
            if (tick && (here || there))
                assert(active_slot[i] && old_active[i] && hypot(at.x - was.x, at.y - was.y) < 24);
        }
        memcpy(old_paths, paths[n], sizeof old_paths);
        memcpy(old_active, active_slot, sizeof old_active);
        if (!was_on && show.on) {
            int id = show.cue.id;
            assert(id != last_story);
            last_story = id;
            stories_seen += !shown[id]++;
            waltzes += id == STORIES - 1;
        }
        // The apex shark and the stories take turns.
        assert(!show.on || apex_state == APEX_IDLE);
        for (int i = 0; i < COUNT; i++)
            thoughts += paths[n][i].pose.on && paths[n][i].pose.age == 0 && paths[n][i].pose.icon;
        if (meal_age == 0) {
            drops++;
            for (int i = 0; i < COUNT; i++)
                assert((flakes[i].bite > 0) == (active_slot[i] && eats_flakes(&paths[n][i])));
        }
        if (meal_age >= 0) {
            assert(apex_state == APEX_IDLE);
            for (int i = 0; i < COUNT; i++)
                if (flakes[i].bite && flakes[i].bite == meal_age) {
                    assert(active_slot[i] && paths[n][i].rush_dir == flakes[i].dir);
                    Point target = flake_position(flakes[i], meal_age);
                    Swimmer fish = paths[n][i];
                    assert(!fish.pose.on);
                    assert(fabs(fish.pos.y - target.y + (fish.route.type < TURTLE ? 0 : 3)) < .01);
                    bites++;
                }
        } else if (old_age >= 0) {
            assert(digestion == DIGEST_TIME - 1);
            meals++;
        }
        if (tick) {
            if (old_flounder.state == 0 && flounder.state == 1)
                flounder_peeks++;
            if (flounder.state == 2 &&
                (flounder.look_x != old_flounder.look_x || flounder.look_y != old_flounder.look_y))
                flounder_glances++;
            if (apex_state == APEX_SWIM)
                assert(flounder.lift == 0.0);
        }
        if (event_frame == 1)
            events++;
        int active = 0;
        for (int i = 0; i < COUNT; i++)
            active += active_slot[i] != 0;
        if (apex_shark.d) {
            apex_frames++;
            if (active == 0)
                apex_empty = 1;
        } else if (apex_empty && apex_state == APEX_IDLE && active >= 5) {
            apex_recovered = 1;
        }
        if (apex_state == APEX_IDLE) {
            if (active < min_active)
                min_active = active;
            if (active > max_active)
                max_active = active;
        }
        int ind = current_population().solo;
        for (int i = 0; i < ind; i++) {
            Swimmer item = paths[n][LIVE_IND_BASE + i];
            assert(isfinite(item.pos.x) && isfinite(item.pos.y));
            if (tick && (visitors[i].species != old[i].species || visitors[i].color != old[i].color)) {
                assert(visitors[i].color != old[i].color);
                assert(item.pos.x < -36 || item.pos.x > W + 36);
                if (visitors[i].species != old[i].species)
                    changes++;
                else
                    color_only++;
            }
        }
        if (tick) {
            for (int s = 0; s < 2; s++) {
                if (shoals[s].color != old_shoals[s].color) {
                    assert(shoals[s].color != shoals[1 - s].color);
                    shoal_changes++;
                }
            }
            int nsides = current_population().sides;
            for (int k = 0; k < nsides; k++) {
                if (sides[k].color != old_sides[k].color) {
                    assert(sides[k].state == 3 && sides[k].lift > 0.99);
                    side_changes++;
                }
            }
        }
        if (tick % 37 == 0)
            frame(n);
    }
    assert(stories_seen > STORIES * 2 / 3 && waltzes >= 2 && thoughts > 20 && thoughts < 80);
    assert(drops >= 5 && meals >= drops - 1 && bites > drops);
    assert(events > 2 && events < 15 && changes > 50);
    assert(color_only > 5 && shoal_changes > 2 && side_changes > 2);
    assert(max_active - min_active >= 6);
    assert(apex_frames > 120 && apex_empty && apex_recovered);
    assert(flounder_peeks >= 5 && flounder_glances >= 15);

    check_attacks();
    check_flock();
    check_keys();

    // Simulate live resizing across ultrawide, wide-short, and portrait screens,
    // including creature count bumps and subtractions.
    static const int live_sizes[][4] = {
        {960, 270, CREATURES_AUTO, 0},
        {752, 423, CREATURES_AUTO, 0},
        {960, 240, CREATURES_DELTA, 8},
        {688, 288, CREATURES_DELTA, -5},
        {270, 480, CREATURES_EXACT, 14},
    };
    for (size_t s = 0; s < sizeof live_sizes / sizeof *live_sizes; s++) {
        creature_mode = live_sizes[s][2];
        creature_arg = live_sizes[s][3];
        assert(resize_canvas(live_sizes[s][0], live_sizes[s][1]));
        unsigned saved = seed;
        seed = 42;
        scenery();
        seed = saved;
        int wide_changes = 0;
        apex_timer = 1 << 20; // Count ordinary comings and goings.
        int ind = current_population().solo;
        for (int tick = 0; tick < 9000; tick++) {
            int n = tick % FRAMES;
            Visitor old[INDIVIDUALS];
            memcpy(old, visitors, sizeof old);
            live_paths(n);
            for (int i = 0; i < ind; i++) {
                Swimmer item = paths[n][LIVE_IND_BASE + i];
                assert(isfinite(item.pos.x) && isfinite(item.pos.y));
                if (old[i].inner_ratio &&
                    (visitors[i].species != old[i].species || visitors[i].color != old[i].color)) {
                    assert(item.pos.x < -36 || item.pos.x > W + 36);
                    wide_changes++;
                }
            }
            if (tick % 151 == 0)
                frame(n);
        }
        assert(wide_changes > ind);
    }
    creature_mode = CREATURES_AUTO;
    creature_arg = 0;
    check_scenes();
    free_canvas();
    printf("20 simulated minutes: %d species + %d recolor arrivals, %d shoal + %d side swaps, "
           "active %d..%d, %d events, %d/%d stories, %d waltzes, %d thoughts "
           "(+ 5 live resize modes)\n",
           changes, color_only, shoal_changes, side_changes, min_active, max_active, events, stories_seen, STORIES,
           waltzes, thoughts);
}
