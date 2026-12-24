#include <SDL3/SDL.h>

int dismiss(const SDL_Event *event, int saver, Uint64 elapsed) {
    if (event->type == SDL_EVENT_QUIT)
        return 1;
    if (event->type == SDL_EVENT_KEY_DOWN)
        return saver || event->key.key == SDLK_ESCAPE;
    if (!saver)
        return 0;
    if (event->type == SDL_EVENT_MOUSE_MOTION)
        return elapsed > 300 && (event->motion.xrel || event->motion.yrel);
    return event->type == SDL_EVENT_MOUSE_BUTTON_DOWN || event->type == SDL_EVENT_MOUSE_WHEEL ||
           event->type == SDL_EVENT_FINGER_DOWN || event->type == SDL_EVENT_WINDOW_FOCUS_LOST;
}

// Pick a logical pixel-art canvas that matches the display's aspect ratio
// with crisp integer pixel scaling and zero letterboxing or distortion.
void canvas_size(int out_w, int out_h, int *cw, int *ch) {
    if (out_w <= 0 || out_h <= 0) {
        *cw = REF_W;
        *ch = REF_H;
        return;
    }
    double target = (double)out_w * REF_H >= (double)out_h * REF_W
                        ? (double)out_h / REF_H
                        : sqrt((double)out_w * out_h / ((double)REF_W * REF_H));
    // Zoom out so the tank reads as large and its residents as small.
    int scale = (int)lround(target / 1.5);
    if (scale < 1)
        scale = 1;
    while (scale > 1 && (out_h / scale < 200 || out_w / scale < 200))
        scale--;
    while ((out_w + scale - 1) / scale > 1920 || (out_h + scale - 1) / scale > 1920)
        scale++;
    int w = (int)lround((double)out_w / scale);
    int h = (int)lround((double)out_h / scale);
    if (w < 160)
        w = 160;
    if (h < 160)
        h = 160;
    *cw = w;
    *ch = h;
}

static SDL_Texture *make_texture(SDL_Renderer *renderer, int w, int h) {
    SDL_Texture *texture =
        SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, w, h);
    if (texture && !SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST)) {
        SDL_DestroyTexture(texture);
        return NULL;
    }
    return texture;
}

static int adapt_canvas(SDL_Renderer *renderer, SDL_Texture **texture, int w, int h) {
    if (*texture && screen && w == W && h == H)
        return 1;
    if (!resize_canvas(w, h))
        return 0;
    unsigned saved = seed;
    seed = scene.seed;
    scenery();
    seed = saved;
    SDL_Texture *next = make_texture(renderer, W, H);
    if (!next)
        return 0;
    SDL_DestroyTexture(*texture);
    *texture = next;
    return 1;
}

// A story cut short by the shark dissolves instead of blinking out.
enum { DISSOLVE = 24 };
static unsigned char *ghost;
static size_t ghost_bytes;
static int ghost_w, fade;

static void cut_story(void) {
    if (!show.on)
        return;
    show.on = 0;
    show.wait = 150;
    unsigned char *copy = realloc(ghost, frame_bytes());
    if (!copy)
        return;
    ghost = copy;
    ghost_bytes = frame_bytes();
    ghost_w = W;
    memcpy(ghost, screen, ghost_bytes);
    fade = DISSOLVE;
}

static void dissolve(void) {
    if (fade <= 0)
        return;
    fade--;
    if (ghost_w != W || ghost_bytes != frame_bytes()) {
        fade = 0;
        return;
    }
    for (size_t i = 0; i < ghost_bytes; i++)
        screen[i] += (ghost[i] - screen[i]) * fade / DISSOLVE;
}

// Requests wait their turn in live_paths(). None count while the shark is about.
void tank_key(unsigned key) {
    if (apex_state != APEX_IDLE || shark_called || !current_population().total)
        return;
    switch (key) {
    case SDLK_SPACE:
        pinches++;
        break;
    case SDLK_D: // Dinner time.
        feast_called = 1;
        break;
    case SDLK_B:
        school_called = 1;
        break;
    case SDLK_S:
        shark_called = 1;
        apex_timer = 0;
        cut_story();
        break;
    }
}

static int run_live(SDL_Window *window, SDL_Renderer *renderer, int limit, int saver) {
    int out_w = REF_W, out_h = REF_H, cw = REF_W, ch = REF_H;
    SDL_GetCurrentRenderOutputSize(renderer, &out_w, &out_h);
    canvas_size(out_w, out_h, &cw, &ch);
    if (!resize_canvas(cw, ch))
        return 1;
    seed = (unsigned)SDL_GetPerformanceCounter() ^ (unsigned)SDL_GetTicksNS();
    setup();
    SDL_Texture *texture = make_texture(renderer, W, H);
    if (!texture)
        return 1;
    SDL_HideCursor();
    if (!saver && !SDL_DisableScreenSaver())
        fprintf(stderr, "Idle inhibition unavailable: %s\n", SDL_GetError());

    seed = (unsigned)SDL_GetPerformanceCounter() ^ (unsigned)SDL_GetTicksNS();
    Uint64 start = SDL_GetTicksNS();
    int status = 0;
    for (Uint64 tick = 0; !limit || tick < (Uint64)limit; tick++) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (dismiss(&event, saver, (SDL_GetTicksNS() - start) / SDL_NS_PER_MS))
                goto done;
            // Holding a key down counts once.
            if (saver || event.type != SDL_EVENT_KEY_DOWN || event.key.repeat)
                continue;
            if (event.key.key == SDLK_F11 || event.key.key == SDLK_F) {
                bool fs = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
                SDL_SetWindowFullscreen(window, !fs);
            } else {
                tank_key(event.key.key);
            }
        }
        if (SDL_GetCurrentRenderOutputSize(renderer, &out_w, &out_h) && out_w > 0 && out_h > 0) {
            canvas_size(out_w, out_h, &cw, &ch);
            if ((cw != W || ch != H) && !adapt_canvas(renderer, &texture, cw, ch)) {
                status = 1;
                goto done;
            }
        }
        int n = tick % FRAMES;
        live_paths(n);
        frame(n);
        dissolve();
        if (!SDL_UpdateTexture(texture, NULL, screen, W * 3) ||
            !SDL_RenderClear(renderer) || !SDL_RenderTexture(renderer, texture, NULL, NULL) ||
            !SDL_RenderPresent(renderer)) {
            status = 1;
            goto done;
        }
        Uint64 deadline = start + (tick + 1) * SDL_NS_PER_SECOND / 30;
        Uint64 now = SDL_GetTicksNS();
        if (deadline > now)
            SDL_DelayNS(deadline - now);
        else if (now - deadline > SDL_NS_PER_SECOND / 4)
            start += now - deadline;
    }
done:
    free(ghost);
    ghost = NULL;
    fade = 0;
    SDL_DestroyTexture(texture);
    return status;
}

int parse_creatures(const char *s, int *mode, int *arg) {
    if (!s || !*s)
        return 0;
    int m = CREATURES_EXACT;
    if (*s == '+' || *s == '-') {
        m = CREATURES_DELTA;
        if (!s[1] || s[1] < '0' || s[1] > '9')
            return 0;
    } else if (*s < '0' || *s > '9') {
        return 0;
    }
    char *end = NULL;
    long val = strtol(s, &end, 10);
    if (!end || *end || val < -1000 || val > 1000)
        return 0;
    *mode = m;
    *arg = (int)val;
    return 1;
}

static void live_usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s [--screensaver] [--creatures N|+N|-N]\n"
            "  --creatures N|+N|-N  Set creature count, or bump/subtract from screen default\n"
            "  --screensaver        Run in screensaver mode (exit on input/focus loss)\n",
            prog);
}

int aquarium_live_main(int argc, char **argv) {
    int saver = 0, test = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--screensaver")) {
            saver = 1;
        } else if (!strcmp(argv[i], "--smoke-test")) {
            test = 1;
        } else if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) {
            live_usage(argv[0]);
            return 0;
        } else if (!strcmp(argv[i], "--creatures") || !strcmp(argv[i], "-c")) {
            if (i + 1 >= argc || !parse_creatures(argv[++i], &creature_mode, &creature_arg)) {
                live_usage(argv[0]);
                return 2;
            }
        } else if (!strncmp(argv[i], "--creatures=", 12)) {
            if (!parse_creatures(argv[i] + 12, &creature_mode, &creature_arg)) {
                live_usage(argv[0]);
                return 2;
            }
        } else {
            live_usage(argv[0]);
            return 2;
        }
    }
    // SDL otherwise inhibits idle by default, which would delay Omarchy's lock.
    if (saver)
        SDL_SetHintWithPriority(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1", SDL_HINT_OVERRIDE);
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    int result = 1;
    if (SDL_Init(SDL_INIT_VIDEO)) {
        int init_w = REF_W, init_h = REF_H;
        SDL_WindowFlags flags = test ? SDL_WINDOW_HIDDEN
                                     : (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                        SDL_WINDOW_RESIZABLE);
        if (!test) {
            const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
            if (mode && mode->w > 0 && mode->h > 0) {
                init_w = mode->w * 2 / 3;
                init_h = mode->h * 2 / 3;
            }
        }
        if (SDL_CreateWindowAndRenderer("Aquarium", init_w, init_h, flags, &window, &renderer)) {
            if (!test)
                SDL_SyncWindow(window);
            result = run_live(window, renderer, test ? 12 : 0, saver);
        }
    }
    if (result)
        fprintf(stderr, "SDL: %s\n", SDL_GetError());
    SDL_EnableScreenSaver();
    free_canvas();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return result;
}
