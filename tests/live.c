#include <assert.h>
#define main aquarium_main
#include "../src/aquarium.c"
#undef main

int main(void) {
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
    printf("10 simulated minutes, %d arrivals, %d events\n", changes, events);
}
