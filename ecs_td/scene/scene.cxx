//
module;
#include <SDL3/SDL.h>
export module scene.scene;

import core.scenebus;

export class Scene{
protected:
    SceneBus& bus;
public:
    Scene(SceneBus& b) : bus(b){};
    virtual ~Scene()=default;

    virtual void init(SDL_Renderer* renderer) = 0;
    virtual void update() = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
    virtual void clean() = 0;
    virtual void handleevent(SDL_Event* event) = 0;

};
