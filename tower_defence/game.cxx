module;
#include <entt/entt.hpp>
export module game;

// import core.ecs;
import core.sdl;
// import core.bus;

import components.transform;
import components.velocity;
import components.drawable;

import systems.movement;
import systems.render;

export class Game {
public:
    entt::registry registry;
    entt::dispatcher bus;
    SDLContext sdl;

    bool running = true;

    Game() {
        sdl.init(800, 600);

        // Create a moving entity
        auto e = registry.create();
        registry.emplace<Transform>(e, 100.f, 100.f);
        registry.emplace<Velocity>(e, 0.5f, 0.2f);
        registry.emplace<Drawable>(e, 50, 50);
    }

    void update() {
        movementSystem(registry);
    }

    void render() {
        renderSystem(registry, sdl);
    }

    void handleEvents() {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                running = false;
        }
    }
};

