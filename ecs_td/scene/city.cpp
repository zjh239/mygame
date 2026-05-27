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

    auto path = "../resources/farm/vegfarm_00001.png";
    house_tex = load_texture(renderer, path);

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
        // convert from map coord to screen coord.
        vec2 a=vec2(pos.x - camera->x, pos.y - camera->y)*camera->zoom;
        SDL_FRect rect={a.x, a.y,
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
        // build_house(mesh_id);
        // send a signal to build the house?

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
    spdlog::trace("Mouse: [{}, {}]", x, y);
    city_map->get_mesh_vertex(x,y,camera);
    vec2 vert = city_map->get_screen_xy(x,y,camera);

    auto keystate = SDL_GetKeyboardState(NULL);
        if(keystate[SDL_SCANCODE_Q]){
            build_house(static_cast<int>(vert.x), static_cast<int>(vert.y));
        }

    auto view = reg_.view<Position, Preselect>();
    for (auto kk : view){
        auto& pos = view.get<Position>(kk);
        pos.x = x;
        pos.y = y;
    }

};

void City::build_house(const int x, const int y){

    entt::entity house = reg_.create();
    reg_.emplace<Size>(house, 240, 160);
    reg_.emplace<Position>(house, x, y);
    // the position need to be given according to mouse.
    reg_.emplace<Preselect>(house);
    // reg_.emplace<Animator>(house, 49, 0, player_tex);
    reg_.emplace<Texture>(house, house_tex);
};

