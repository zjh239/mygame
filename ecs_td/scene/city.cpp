//city.cpp

#include <spdlog/spdlog.h>
#include "city.hpp"
#include "systems.hpp"

import object;
import vars;
import components;
import core.scenebus;
import tex_manager;

void City::init(SDL_Renderer* renderer){

    camera = new Camera;
    camera->x = 0.0;
    camera->y = 0.0;
    camera->w = 0.0;
    camera->h = 0.0;
    camera->zoom = 1.0;

    std::random_device seed;
    gen = std::mt19937(seed());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    float r = dis(gen);

    // Connect signals and functions
    // eventbus_.sink<hitEvent>().connect<&City::onBulletHit>(*this);

    city_map = new Map;
};

void City::update(){
    keyinput();
    if (scene_change){
        spdlog::critical("Starting scene change.");
        clean();
        bus.emitSignal(SceneID::Menu);
    }
};

void City::render(SDL_Renderer* renderer){

    anim_proceed(reg_);
    city_map->draw_grid(renderer, camera);

    auto view = reg_.view<Texture, Position, Size>();
    view.each([renderer, this](const auto& tex, const auto& pos, const auto& size){

        SDL_FRect rect={pos.x - camera->x, pos.y - camera->y,
            static_cast<float>(size.w)*camera->zoom, static_cast<float>(size.h)*camera->zoom};
        SDL_RenderTexture(renderer, tex.texture, NULL, &rect);
    });
};

void City::clean(){
    reg_.clear();
    eventbus_.disconnect(this);

};
void City::handleevent(SDL_Event* event){};
void City::keyinput(){
    auto keystate = SDL_GetKeyboardState(NULL);
    camera->camera_update();
    if(keystate[SDL_SCANCODE_P]){
        scene_change = true;
    }
};


