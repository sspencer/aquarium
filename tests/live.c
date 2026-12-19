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

int main(void) {
    check_canvas_sizes();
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
        for (int i = 0; i < INDIVIDUALS; i++) {
            Swimmer item = paths[n][COUNT-INDIVIDUALS+i];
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

    // Simulate live resizing across ultrawide, wide-short, and portrait screens.
    static const int live_sizes[][2] = {{960, 270}, {960, 240}, {688, 288}, {270, 480}};
    for (size_t s = 0; s < sizeof live_sizes / sizeof *live_sizes; s++) {
        assert(resize_canvas(live_sizes[s][0], live_sizes[s][1]));
        unsigned saved = seed;
        seed = 42;
        scenery();
        seed = saved;
        int wide_changes = 0;
        for (int tick = 0; tick < 3600; tick++) {
            int n = tick % FRAMES;
            Visitor old[INDIVIDUALS];
            memcpy(old, visitors, sizeof old);
            live_paths(n);
            for (int i = 0; i < INDIVIDUALS; i++) {
                Swimmer item = paths[n][COUNT - INDIVIDUALS + i];
                assert(isfinite(item.pos.x) && isfinite(item.pos.y));
                if (visitors[i].species != old[i].species) {
                    assert(item.pos.x < -36 || item.pos.x > W + 36);
                    wide_changes++;
                }
            }
            if (tick % 60 == 0)
                frame(n);
        }
        assert(wide_changes > 5);
    }
    free_canvas();
    printf("10 simulated minutes, %d arrivals, %d events (+ 4 live resize modes)\n", changes, events);
}
