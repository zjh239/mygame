module;
#include <SDL3/SDL.h>
export module scene;

import ecs;

export class Scene{
public:
    Scene(){};
    virtual ~Scene()=default;

    virtual void init(SDL_Renderer* renderer, ecs::Ecs* ecs) = 0;
    virtual void update() = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
    virtual void clean() = 0;
    virtual void handleevent(SDL_Event* event) = 0;

};
