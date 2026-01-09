module;
#include <list>
#include <random>
#include <typeinfo>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <spdlog/spdlog.h>


export module scene.menu;

import scene.scene;
import vars;
import core.scenebus;

export class Menu: public Scene{

bool change_scene = false;

public:
// Menu()=default;
// Menu() {};
using Scene::Scene;

virtual ~Menu()=default;

void init(SDL_Renderer* renderer) override{

};

void update() override{
    keyinput();
    if (change_scene){
        spdlog::critical("Starting scene change.");
        clean();
        bus.emitSignal(SceneID::City);
    }
};

void render(SDL_Renderer* renderer) override{

};

void clean() override{

};

void handleevent(SDL_Event* event) override {

};

void keyinput(){
    auto keystate = SDL_GetKeyboardState(NULL);
    if(keystate[SDL_SCANCODE_P]){
        change_scene = true;
    }
};
};
