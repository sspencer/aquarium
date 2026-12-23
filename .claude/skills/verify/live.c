// Render the live tank off-screen: live W H [creatures] writes four RGB24 frames.
#define main aquarium_main
#include "src/aquarium.c"
#undef main

int main(int argc, char **argv) {
    if (argc < 3 || !resize_canvas(atoi(argv[1]), atoi(argv[2])))
        return 2;
    if (argc > 3 && !parse_creatures(argv[3], &creature_mode, &creature_arg))
        return 2;
#if __has_include("src/scene.h")
    if (getenv("SCENE_SEED"))
        new_scene();
#endif
    setup();
    seed = 713;
    for (int tick = 0; tick <= 2400; tick++) {
        live_paths(tick % FRAMES);
        if (tick % 700 == 300) {
            frame(tick % FRAMES);
            fwrite(screen, 1, frame_bytes(), stdout);
        }
    }
    free_canvas();
    return 0;
}
