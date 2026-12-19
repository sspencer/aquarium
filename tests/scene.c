// Exercise the renderer in memory without writing video or preview files.
#include <assert.h>
#include "../src/aquarium.c"

#ifdef CHECK_PIERS
static void check_piers(void) {
    for (int x = 24; x < W; x += 432) {
        Swimmer fish = {
            .route = {.type = 0, .laps = 1, .rx = 100, .size = 2}, .pos = {x, 90}, .depth = .80};
        Swimmer marker = {
            .route = {.type = 0, .laps = 1, .rx = 100, .size = 1}, .pos = {240, 90}, .depth = .10};
        Swimmer list[] = {fish, marker};
        memcpy(screen, backdrop, sizeof screen);
        paint_school(list, 2, 0);
        assert(memcmp(screen[90][x], backdrop[90][x], 3) == 0);
        fish.depth = .15;
        paint_school(&fish, 1, 0);
        assert(memcmp(screen[90][x], backdrop[90][x], 3) != 0);
    }
}
#endif

int main(void) {
    setup();
    plan_paths();
    smooth_paths();
    for (int k = 0; k < 6; k++) {
        int rows = 0;
        while (sprites[k][rows]) {
            assert(strlen(sprites[k][rows]) <= (size_t)widths[k]);
            rows++;
        }
        assert(rows == heights[k]);
    }
    for (int n = 0; n < FRAMES; n++) {
        for (int i = 0; i < COUNT; i++) {
            Swimmer a = paths[n][i];
            assert(isfinite(a.pos.x) && isfinite(a.pos.y));
            assert(a.depth >= 0 && a.depth <= 1);
            assert(fabs(a.pos.y - paths[(n + 1) % FRAMES][i].pos.y) < 6);
        }
        frame(n);
        assert(sprite_haze == 0);
    }
#ifdef CHECK_PIERS
    check_piers();
#endif
    puts("900 frames checked");
    return 0;
}
