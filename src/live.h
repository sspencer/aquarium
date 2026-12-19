#include <SDL3/SDL.h>

static int dismiss(const SDL_Event *event, int saver, Uint64 elapsed) {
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

static int run_live(SDL_Renderer *renderer, SDL_Texture *texture, int limit, int saver) {
    if (!SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST) ||
        !SDL_SetRenderLogicalPresentation(renderer, W, H, SDL_LOGICAL_PRESENTATION_LETTERBOX))
        return 1;
    SDL_HideCursor();
    if (!saver && !SDL_DisableScreenSaver())
        fprintf(stderr, "Idle inhibition unavailable: %s\n", SDL_GetError());

    setup();
    seed = (unsigned)SDL_GetPerformanceCounter() ^ (unsigned)SDL_GetTicksNS();
    Uint64 start = SDL_GetTicksNS();
    for (Uint64 tick = 0; !limit || tick < (Uint64)limit; tick++) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (dismiss(&event, saver, (SDL_GetTicksNS() - start) / SDL_NS_PER_MS))
                return 0;
        }
        int n = tick % FRAMES;
        live_paths(n);
        frame(n);
        if (!SDL_UpdateTexture(texture, NULL, screen, sizeof screen[0]) ||
            !SDL_RenderClear(renderer) || !SDL_RenderTexture(renderer, texture, NULL, NULL) ||
            !SDL_RenderPresent(renderer))
            return 1;
        Uint64 deadline = start + (tick + 1) * SDL_NS_PER_SECOND / 30;
        Uint64 now = SDL_GetTicksNS();
        if (deadline > now)
            SDL_DelayNS(deadline - now);
        else if (now - deadline > SDL_NS_PER_SECOND / 4)
            start += now - deadline;
    }
    return 0;
}

int main(int argc, char **argv) {
    int saver = 0, test = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--screensaver"))
            saver = 1;
        else if (!strcmp(argv[i], "--smoke-test"))
            test = 1;
        else
            return 2;
    }
    // SDL otherwise inhibits idle by default, which would delay Omarchy's lock.
    if (saver)
        SDL_SetHintWithPriority(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1", SDL_HINT_OVERRIDE);
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *texture = NULL;
    int result = 1;
    if (SDL_Init(SDL_INIT_VIDEO) &&
        SDL_CreateWindowAndRenderer("Aquarium", W, H, test ? SDL_WINDOW_HIDDEN : SDL_WINDOW_FULLSCREEN,
                                    &window, &renderer)) {
        texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, W, H);
        if (texture)
            result = run_live(renderer, texture, test ? 12 : 0, saver);
    }
    if (result)
        fprintf(stderr, "SDL: %s\n", SDL_GetError());
    SDL_EnableScreenSaver();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return result;
}
