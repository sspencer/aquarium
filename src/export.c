#include "aquarium.h"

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
