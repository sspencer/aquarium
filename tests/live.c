#include <assert.h>
#define main aquarium_main
#include "../src/aquarium.c"
#undef main

static void check_canvas_sizes(void) {
    static const int displays[][2] = {
        {1920, 1080}, {2560, 1440}, {3840, 2160}, {2560, 1080}, {3440, 1440}, {3840, 1080},
        {5120, 1440}, {1920, 515},  {1920, 480},  {1920, 1200}, {1600, 1200}, {1080, 1920},
    };
    int cw, ch;
    canvas_size(0, 0, &cw, &ch);
    assert(cw == REF_W && ch == REF_H);
    canvas_size(1920, 1080, &cw, &ch);
    assert(cw == 480 && ch == 270);
    canvas_size(3440, 1440, &cw, &ch);
    assert(cw == 688 && ch == 288);
    canvas_size(3840, 1080, &cw, &ch);
    assert(cw == 960 && ch == 270);
    canvas_size(1080, 1920, &cw, &ch);
    assert(cw == 270 && ch == 480);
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

int main(void) {
    check_canvas_sizes();
    check_creatures_cli();
    SDL_Event e = {.type = SDL_EVENT_KEY_DOWN};
    e.key.key = SDLK_A;
    assert(dismiss(&e, 1, 0) && !dismiss(&e, 0, 0));
    e.key.key = SDLK_ESCAPE;
    assert(dismiss(&e, 0, 0));
    e.type = SDL_EVENT_MOUSE_MOTION;
    e.motion.xrel = 1;
    assert(!dismiss(&e, 1, 100) && dismiss(&e, 1, 400) && !dismiss(&e, 0, 400));
    setup();
    seed = 713;
    int changes = 0, events = 0;
    for (int tick = 0; tick < 18000; tick++) {
        int n = tick % FRAMES;
        Visitor old[INDIVIDUALS];
        memcpy(old, visitors, sizeof old);
        live_paths(n);
        if (event_frame == 1)
            events++;
        int ind = current_population().solo;
        for (int i = 0; i < ind; i++) {
            Swimmer item = paths[n][LIVE_IND_BASE + i];
            assert(isfinite(item.pos.x) && isfinite(item.pos.y));
            if (tick && visitors[i].species != old[i].species) {
                assert(visitors[i].color != old[i].color);
                assert(item.pos.x < -36 || item.pos.x > W+36);
                changes++;
            }
        }
        if (tick % 37 == 0)
            frame(n);
    }
    assert(events > 2 && events < 15 && changes > 50);

    // Simulate live resizing across ultrawide, wide-short, and portrait screens,
    // including creature count bumps and subtractions.
    static const int live_sizes[][4] = {
        {960, 270, CREATURES_AUTO, 0},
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
        int ind = current_population().solo;
        for (int tick = 0; tick < 3600; tick++) {
            int n = tick % FRAMES;
            Visitor old[INDIVIDUALS];
            memcpy(old, visitors, sizeof old);
            live_paths(n);
            for (int i = 0; i < ind; i++) {
                Swimmer item = paths[n][LIVE_IND_BASE + i];
                assert(isfinite(item.pos.x) && isfinite(item.pos.y));
                if (old[i].inner_ratio && visitors[i].species != old[i].species) {
                    assert(item.pos.x < -36 || item.pos.x > W + 36);
                    wide_changes++;
                }
            }
            if (tick % 60 == 0)
                frame(n);
        }
        assert(wide_changes > 5);
    }
    creature_mode = CREATURES_AUTO;
    creature_arg = 0;
    free_canvas();
    printf("10 simulated minutes, %d arrivals, %d events (+ 4 live resize modes)\n", changes, events);
}
