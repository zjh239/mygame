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

    city_map->render_diamond(renderer, camera->zoom);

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

void City::handleevent(SDL_Event* event){
    if (event->type == SDL_EVENT_KEY_DOWN &&
        event->key.scancode == SDL_SCANCODE_P &&
        !event->key.repeat)          // ignore OS key-repeat events
    {
        scene_change = true;
    }

    // if (event->type == SDL_EVENT_MOUSE_MOTION) {
        // float x = event->motion.x;
        // float y = event->motion.y;
        // float dx = event->motion.xrel;  // relative movement since last frame
        // float dy = event->motion.yrel;
        // spdlog::debug("Mouse: {}, {}  (delta: {}, {})", x, y, dx, dy);
    // }



};

void City::keyinput(){

    camera->camera_update(); // because camera is moved by keys.

    float x, y;
    SDL_GetMouseState(&x, &y);  // screen xy.
    // vec2i meshid = city_map->get_mesh(x, y, camera);
    // spdlog::debug("Mouse: {}, {}, Mesh: {}, {}", x, y, meshid.x, meshid.y);
    city_map->get_mesh_vertex(x,y,camera);
    // spdlog::info("Vertex of this mesh: {}, {}", vertex.x, vertex.y);

};


