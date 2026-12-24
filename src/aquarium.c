// Shared frame renderer for RGB24 export and SDL playback.
#include "aquarium.h"
// Signed current and its integrated displacement over a scenery cycle.
double flow, drift_x;
// The frame being painted, and a clock that keeps counting in live mode.
int shot;
long tank_clock;
#ifndef AQUARIUM_SPLIT
#include "pixels.h"
#include "shark.h"
#include "stage.h"
#include "residents.h"
#ifdef LIVE
#include "daylight.h"
#endif
#include "jelly.h"
#include "flounder.h"
#include "water.h"
#include "scene.h"
#include "relics.h"
#include "plants.h"
#include "quiet.h"
#include "reef.h"
#endif

void frame(int n) {
    double p = tau * n / FRAMES;
    flow = sin(p);
    drift_x = -14 * cos(p);
    int wh = water_h();
    int span = W > 50 ? W - 50 : W;
    int margin = W > 50 ? 25 : 0;
    int motes = (int)lround(98.0 * W * wh / (REF_W * 225.0));
    if (motes < 20)
        motes = 20;
    if (HOLIDAY)
        motes = 0;
#ifdef LIVE
    motes = motes * 3 / 5;
    tank_clock = lap_start + n;
    long clock = tank_clock / CALM;
#else
    long clock = tank_clock = n;
#endif
    memcpy(screen, backdrop, frame_bytes());
    shot = n;
    background(event_time(n), p);
    for (int i = 0; i < motes; i++) {
        int x = margin + (int)vary(3000 + i, span) + drift_x + 4 * sin(3 * p + i);
        int y = wh - 1 - (i * 73 + clock / 4) % wh;
        dot(x, y, i % 3 ? 0x66a5ba : 0xdbffff);
        if (i % 13 == 0) {
            box(x - 1, y, 3, 1, 0x9ecde1);
            box(x, y - 1, 1, 3, 0xdafaff);
        }
    }
    if (HOLIDAY)
        snowfall(clock, p);
    int streams = W >= 720 ? 4 : W >= 580 ? 3 : 2;
    int bubbles = streams * 5;
    for (int i = 0; i < bubbles; i++) {
        int sx = W / 8 + vary(20 + i % streams, W * 3 / 4);
        int x = sx + 8 * sin(6 * p + i) + i % 7;
        int y = wh - 1 - (i * 83 + clock) % wh;
        int r = i % 3 + 1;
        // Clear bubbles: a bright rim, a highlight, and the view straight through.
        for (int k = 0; k < 6 * r; k++)
            tint(x + lround(r * cos(tau * k / (6 * r))), y + lround(r * sin(tau * k / (6 * r))), 0x9cecf0, .8);
        dot(x - r / 2, y - r / 2, 0xf0ffff);
    }
    plankton(p);
    reef(n, p);
#ifdef LIVE
    local_light();
#endif
}
#ifndef AQUARIUM_SPLIT
#ifdef LIVE
#include "live.h"
int main(int argc, char **argv) {
    return aquarium_live_main(argc, argv);
}
#elif !defined(SCENE_TEST)
int main(int argc, char **argv) {
    int start = 0, end = FRAMES;
    if (argc > 1) {
        char *tail;
        long value = strtol(argv[1], &tail, 10);
        if (argc != 2 || *tail || tail == argv[1] || value < 0 || value >= FRAMES)
            return 2;
        start = (int)value;
        end = start + 1;
    }
    struct timespec now = {0};
    timespec_get(&now, TIME_UTC);
    seed = (unsigned)(now.tv_sec ^ now.tv_nsec);
    setup();
    plan_paths();
    smooth_paths();
    size_t bytes = frame_bytes();
    for (int i = start; i < end; i++) {
        frame(i);
        if (fwrite(screen, 1, bytes, stdout) != bytes) {
            free_canvas();
            return 1;
        }
    }
    int err = fflush(stdout) != 0;
    free_canvas();
    return err;
}
#endif
#endif
