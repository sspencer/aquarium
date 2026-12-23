#include <time.h>
// Sample once per render, independently of the deterministic scenery.
static struct {
    int start, duration, direction, depth;
} visit;
static void schedule_visit(void) {
    const char *fixed = getenv("SHARK_SEED");
    struct timespec now = {0};
    timespec_get(&now, TIME_UTC);
    unsigned saved = seed;
    seed = fixed ? (unsigned)strtoul(fixed, NULL, 10) : (unsigned)(now.tv_sec ^ now.tv_nsec);
    unsigned chosen = seed;
    visit.duration = CALM * (420 + pick(46));
    visit.start = 55 + pick(FRAMES - 110 - visit.duration);
    visit.direction = pick(2) ? 1 : -1;
    visit.depth = 125 + pick(22);
    seed = saved;
    fprintf(stderr, "SHARK_SEED=%u, patrol %.1f to %.1f seconds, facing %s\n", chosen,
            visit.start / 30., (visit.start + visit.duration) / 30.,
            visit.direction > 0 ? "right" : "left");
}
static Shark patrol(int n) {
    double t = (n - visit.start) / (double)visit.duration;
    if (t < 0 || t >= 1)
        return (Shark){-500, 0, 0};
    double drift = t + .026 * sin(tau * t);
    return (Shark){W / 2 + visit.direction * (int)lround((W + 240) * (drift - .5)),
                   (int)lround(water_y(visit.depth)) +
                       (int)lround(10 * sin(tau * t) + 2 * sin(4 * tau * t)),
                   visit.direction};
}
