// Shared frame renderer for RGB24 export and SDL playback.
#include "pixels.h"
#include "shark.h"
// Signed current and its integrated displacement over a scenery cycle.
static double flow, drift_x;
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

static void frame(int n) {
    double p = tau * n / FRAMES;
    flow = sin(p);
    drift_x = -14 * cos(p);
    int wh = water_h();
    int span = W > 50 ? W - 50 : W;
    int margin = W > 50 ? 25 : 0;
    int motes = (int)lround(98.0 * W * wh / (REF_W * 225.0));
    if (motes < 20)
        motes = 20;
    int wrap = wh * (FRAMES / wh + 2);
    int rise = n, sink = n / 4;
#ifdef LIVE
    // Count frames instead of cycles so the drift never jumps at the end of one.
    static unsigned clock;
    clock++;
    rise = clock / 2 % wh;
    sink = clock / 8 % wh;
    motes = motes * 3 / 5;
#endif
    memcpy(screen, backdrop, frame_bytes());
    background(event_time(n), p);
    for (int i = 0; i < motes; i++) {
        int x = margin + (scene.on ? vary(3000 + i, span) : i * 137 % span) + drift_x + 4 * sin(3 * p + i);
        int y = (i * 73 + wrap - sink) % wh;
        dot(x, y, i % 3 ? 0x66a5ba : 0xdbffff);
        if (i % 13 == 0) {
            box(x - 1, y, 3, 1, 0x9ecde1);
            box(x, y - 1, 1, 3, 0xdafaff);
        }
    }
    int streams = W >= 720 ? 4 : W >= 580 ? 3 : 2;
    int bubbles = streams * (scene.on ? 5 : 12);
    for (int i = 0; i < bubbles; i++) {
        int sx = streams == 2 ? (int)lround((i % 2 ? 302.0 : 132.0) * W / REF_W)
                              : (int)lround((0.18 + 0.64 * (i % streams) / (streams - 1)) * W);
        if (scene.on)
            sx = W / 8 + vary(20 + i % streams, W * 3 / 4);
        int x = sx + 8 * sin(6 * p + i) + i % 7;
        int y = (i * 83 + wrap - rise) % wh;
        int r = i % 3 + 1;
        oval(x, y, r, r, 0x5ac9d4);
        oval(x, y, r - 1, r - 1, 0x164968);
        dot(x - 1, y - r + 1, 0xb5ffea);
    }
    plankton(p);
    reef(n, p);
#ifdef LIVE
    local_light();
#endif
}
#ifdef LIVE
#include "live.h"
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
