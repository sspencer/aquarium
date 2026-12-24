#include <time.h>

// One layout per run, shared by stills, movies and live tanks.
static struct {
    int flip, mood, flora, arches, gap, shift, kind[2];
    unsigned seed;
    double chest, eels, relic[2]; // Fractions of the width. Zero means absent.
} scene = {.seed = 42, .chest = 327. / REF_W};

// Layout choices come from the scene seed alone, so a resize keeps the same tank.
static unsigned vary(unsigned k, unsigned n) {
    k = (k ^ scene.seed) * 2654435761u;
    k = (k ^ (k >> 15)) * 2246822519u;
    return (k ^ (k >> 13)) % n;
}

static int site_x(double site) {
    return (int)lround(site * W);
}

// Keep plants from burying the chest, relics and eel colony.
static int clearing(int x) {
    const double sites[] = {scene.chest, scene.eels, scene.relic[0], scene.relic[1]};
    for (int i = 0; i < 4; i++)
        if (sites[i] > 0 && abs(x - site_x(sites[i])) < 50)
            return 1;
    return 0;
}

static int tall(unsigned k, int h) {
    return h * (65 + (int)vary(k + 500, 71)) / 100;
}

// Deal the open floor sites to a chest, up to two relics and an eel colony.
static void roll_scene(const double *sites, int n, int chest) {
    double deal[8] = {0};
    const char *fixed = getenv("SCENE_SEED");
    scene.seed = fixed ? (unsigned)strtoul(fixed, NULL, 10) : seed;
    fprintf(stderr, "SCENE_SEED=%u\n", scene.seed);
    seed = scene.seed;
    for (int i = 0; i < n; i++) {
        int j = pick(i + 1);
        deal[i] = deal[j];
        deal[j] = sites[i];
    }
    scene.flip = pick(2);
    scene.mood = pick(5);
    scene.flora = pick(4);
    scene.arches = pick(4);
    scene.gap = 101 + 2 * pick(25);
    scene.shift = pick(scene.gap) - scene.gap / 2;
    scene.chest = chest ? deal[--n] : 0;
    scene.relic[0] = deal[--n];
    scene.eels = deal[--n];
    scene.relic[1] = n && pick(2) ? deal[--n] : 0;
    scene.kind[0] = pick(6);
    scene.kind[1] = (scene.kind[0] + 1 + pick(5)) % 6;
    seed = scene.seed;
}

// Wash the water and stonework in the run's color mood. Residents keep their own colors.
static void tint_scene(void) {
    static const double moods[][3] = {
        {1, 1, 1}, {1.4, .87, 1.08}, {.93, 1.1, .88}, {.85, .92, 1.24}, {1.3, 1, .9}};
    for (size_t i = 0; i < frame_bytes(); i++) {
        double gain = moods[scene.mood][i % 3];
        deep[i] = fmin(255, deep[i] * gain);
        backdrop[i] = fmin(255, backdrop[i] * gain);
    }
}

// Save just the stone or candy columns between the far and near swimmers.
// Each theme snapshots the scene immediately before adding these two columns.
static int pier_x(int side);
static void mark_piers(void) {
    for (size_t i = 0; i < mask_bytes(); i++)
        front_mask[i] = memcmp(backdrop + 3 * i, screen + 3 * i, 3) != 0;
}

static void overlay_piers(void) {
    for (int side = 0; side < 2; side++) {
        int x = pier_x(side);
        int left = x < 22 ? 0 : x - 22, right = x + 22 > W ? W : x + 22;
        for (int j = 0; j < H; j++)
            for (int i = left; i < right; i++)
                if (*mask_px(front_mask, i, j))
                    memcpy(px(screen, i, j), px(backdrop, i, j), 3);
    }
}

static void finish_scene(void) {
    memcpy(backdrop, screen, frame_bytes());
    for (size_t i = 0; i < mask_bytes(); i++)
        opening[i] = memcmp(deep + 3 * i, screen + 3 * i, 3) == 0;
    tint_scene();
}
