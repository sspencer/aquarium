// Exercise the renderer in memory without writing video or preview files.
#include <assert.h>
#include "../src/aquarium.c"

#ifdef CHECK_PIERS
static void check_piers(void) {
    for (int x = 24; x < W; x += W - 48) {
        Swimmer fish = {
            .route = {.type = 0, .laps = 1, .rx = 100, .size = 2}, .pos = {x, 90}, .depth = .80};
        Swimmer marker = {
            .route = {.type = 0, .laps = 1, .rx = 100, .size = 1}, .pos = {W / 2, 90}, .depth = .10};
        Swimmer list[] = {fish, marker};
        memcpy(screen, backdrop, frame_bytes());
        paint_school(list, 2, 0);
        assert(memcmp(px(screen, x, 90), px(backdrop, x, 90), 3) == 0);
        fish.depth = .15;
        paint_school(&fish, 1, 0);
        assert(memcmp(px(screen, x, 90), px(backdrop, x, 90), 3) != 0);
    }
}
#endif

static void check_size(int w, int h) {
    assert(resize_canvas(w, h));
    seed = 42;
    setup();
    plan_paths();
    smooth_paths();
    for (int n = 0; n < FRAMES; n += 150) {
        for (int i = 0; i < COUNT; i++) {
            Swimmer a = paths[n][i];
            assert(isfinite(a.pos.x) && isfinite(a.pos.y));
            assert(a.depth >= 0 && a.depth <= 1);
        }
        frame(n);
        assert(sprite_haze == 0);
    }
}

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
    memset(screen, 0, frame_bytes());
    crab_decor(DROP_FRAME - 1, crab_phase(DROP_FRAME - 1, 0));
    assert(memcmp(screen, screen + 3, frame_bytes() - 3) == 0);
    crab_decor(LAND_FRAME, crab_phase(LAND_FRAME, 0));
    assert(*px(screen, W / 2 + 17, floor_y(235)) == 0xff);
    assert(lid_height(crab_phase(LAND_FRAME, 0)) == 0);
    assert(lid_height(crab_phase(680, 0)) == 1);
#endif
    static const int sizes[][2] = {{688, 288}, {960, 270}, {960, 240}, {480, 300}, {270, 480}};
    for (size_t i = 0; i < sizeof sizes / sizeof *sizes; i++)
        check_size(sizes[i][0], sizes[i][1]);
    free_canvas();
    puts("900 frames + 5 display aspect ratios checked");
    return 0;
}
