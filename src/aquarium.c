// Shared frame renderer for RGB24 export and SDL playback.
#include "pixels.h"
#include "water.h"
#include "plants.h"
#include "reef.h"

static void frame(int n) {
    double p = tau * n / FRAMES;
    memcpy(screen, backdrop, sizeof screen);
    background(event_time(n), p);
    for (int i = 0; i < 98; i++) {
        int x = 25 + (i * 137) % 430 + 4 * sin(3 * p + i);
        int y = (i * 73 + 225 - n / 4) % 225;
        dot(x, y, i % 3 ? 0x66a5ba : 0xdbffff);
        if (i % 13 == 0) {
            box(x - 1, y, 3, 1, 0x9ecde1);
            box(x, y - 1, 1, 3, 0xdafaff);
        }
    }
    for (int i = 0; i < 24; i++) {
        int x = (i % 2 ? 302 : 132) + 8 * sin(6 * p + i) + i % 7;
        int y = (i * 83 + 900 - n) % 225;
        int r = i % 3 + 1;
        oval(x, y, r, r, 0x5ac9d4);
        oval(x, y, r - 1, r - 1, 0x164968);
        dot(x - 1, y - r + 1, 0xb5ffea);
    }
    reef(n, p);
    garden(p);
    foreground(n, p);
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
    for (int i = start; i < end; i++) {
        frame(i);
        if (fwrite(screen, 1, sizeof screen, stdout) != sizeof screen)
            return 1;
    }
    return fflush(stdout) != 0;
}
#endif
