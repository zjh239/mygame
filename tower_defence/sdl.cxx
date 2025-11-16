module;
#include <SDL3/SDL.h>
export module core.sdl;

export struct SDLContext {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    bool init(int w, int h) {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) return false;

        window = SDL_CreateWindow("EnTT Starter", w, h, SDL_WINDOW_RESIZABLE);
        renderer = SDL_CreateRenderer(window, nullptr);

        return window && renderer;
    }

    ~SDLContext() {
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }
};

