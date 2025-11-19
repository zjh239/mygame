#include "field.hpp"

#include <spdlog/spdlog.h>

import object;
import vars;
import animation;
import components;

void Field::init(SDL_Renderer* renderer){

    std::random_device seed;
    gen = std::mt19937(seed());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    float r = dis(gen);
};
void Field::update(){
    spawnenemy();
};

void Field::render(SDL_Renderer* renderer){};
void Field::clean(){};
void Field::handleevent(SDL_Event* event){};
void Field::keyinput(){};

void Field::spawnenemy(){
    if (dis(gen) > 0.01f){return;}

    entt::entity enemy = reg.create();
    reg.emplace<Size>(enemy, 200, 200);
    reg.emplace<Texture>(enemy, "../resources/fishingboat/fboat_00020.png")
    reg.emplace<Position>(enemy, dis(gen)*(screen_w-200), 0);
    reg.emplace<Velocity>(enemy, 0.0, 3.0);

    auto& pp = reg.get<Position>(enemy);
    spdlog::info("Player pos: {} {}", pp.x, pp.y);

};
