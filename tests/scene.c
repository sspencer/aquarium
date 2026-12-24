// Exercise the renderer in memory without writing video or preview files.
#include <assert.h>
#include "../src/aquarium.c"

static void check_piers(void) {
    for (int side = 0; side < 2; side++) {
        int x = pier_x(side);
        Swimmer fish = {
            .route = {.type = 0, .laps = 1, .rx = 100, .size = 2}, .pos = {x, 130}, .depth = .80};
        Swimmer marker = {
            .route = {.type = 0, .laps = 1, .rx = 100, .size = 1}, .pos = {W / 2, 130}, .depth = .10};
        Swimmer list[] = {fish, marker};
        memcpy(screen, backdrop, frame_bytes());
        int next = 0;
        paint_through(list, 2, &next, .45, 0);
        overlay_piers();
        paint_through(list, 2, &next, 0, 0);
        assert(memcmp(px(screen, x, 130), px(backdrop, x, 130), 3) == 0);
        fish.depth = .15;
        draw_swimmer_item(fish, 0);
        sprite_haze = 0;
        assert(memcmp(px(screen, x, 130), px(backdrop, x, 130), 3) != 0);
    }
}

static void check_feeding(void) {
    assert(meal_start > 0 && meal_start + LAST_BITE + DIGEST_TIME < FRAMES);
    assert(fabs(cruise_offset(FRAMES)) < 1e-10);
    assert(cruise_offset(1) > 0);
    int rest = meal_start + LAST_BITE;
    assert(cruise_offset(rest + 1) < cruise_offset(rest));
    int bites = 0;
    for (int i = 0; i < COUNT; i++) {
        Flake f = flakes[i];
        assert((f.bite > 0) == eats_flakes(&paths[meal_start][i]));
        if (!f.bite)
            continue;
        assert(f.drop < f.bite && f.bite <= LAST_BITE);
        Point target = flake_position(f, f.bite);
        assert(flake_position(f, f.drop).y == 0 && target.y > 0 && target.y < water_h());
        Swimmer fish = paths[meal_start + f.bite][i];
        assert(fish.rush_dir == f.dir);
        if (fish.route.type < TURTLE) {
            double w = widths[fish.route.type] * fish.route.size * (1.15 - .30 * fish.depth);
            assert(fabs(fish.pos.x + f.dir * .46 * w - target.x) < .01);
            assert(fabs(fish.pos.y - target.y) < .01);
        } else {
            assert(fabs(fish.pos.x - target.x) < .01 && fabs(fish.pos.y + 3 - target.y) < .01);
        }
        assert(!paths[meal_start + f.bite + RETURN_TIME][i].rush_dir);
        bites++;
    }
    assert(bites >= SCHOOL + INDIVIDUALS);
}

static void check_size(int w, int h) {
    assert(resize_canvas(w, h));
    seed = 42;
    setup();
    plan_paths();
    smooth_paths();
    check_feeding();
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
    check_feeding();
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
    check_piers();
#ifdef CHECK_PARCEL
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
