module;
#include <entt/entt.hpp>
#include <SDL3/SDL.h>
export module systems.render;

// import core.ecs;
import core.sdl;
import components.transform;
import components.drawable;

export void renderSystem(entt::registry& reg, SDLContext& sdl) {
    SDL_SetRenderDrawColor(sdl.renderer, 0, 0, 0, 255);
    SDL_RenderClear(sdl.renderer);

    auto view = reg.view<Transform, Drawable>();

    for (auto entity : view) {
        auto &t = view.get<Transform>(entity);
        auto &d = view.get<Drawable>(entity);

        SDL_FRect rect{t.x, t.y, float(d.w), float(d.h)};
        SDL_SetRenderDrawColor(sdl.renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(sdl.renderer, &rect);
    }

    SDL_RenderPresent(sdl.renderer);
}

