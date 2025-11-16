module;
#include <SDL3/SDL.h>
#include <typeinfo>
#include <functional>

export module menu;
import scene;

import ecs;

export class Menu: public Scene{
public:

    void init(SDL_Renderer* renderer, ecs::Ecs* ecs) override{

    };

    void update() override{
    };

    void render(SDL_Renderer* renderer) override{
    };

    void on_render(std::function<void()> callback){
        callback();
    };

    void clean() override{
    };

    void handleevent(SDL_Event* event) override {

    };

private:
    // EventBus& m_bus;
};
