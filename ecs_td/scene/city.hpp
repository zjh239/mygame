//
#pragma once

#include <vector>
#include <random>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <entt/entt.hpp>

#include "events.hpp"

import scene.map;
import scene.scene;
import camera;

class City : public Scene{

    entt::registry reg_;
    entt::dispatcher eventbus_;

    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
    bool scene_change = false;    // scene change flag.

    Camera* camera=nullptr;
    SDL_Texture* house_tex=nullptr;

    entt::entity selected_;
public:
    // Field(){};
    Map* city_map = nullptr;
    using Scene::Scene;
    ~City(){};

    void init(SDL_Renderer* renderer) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;
    void clean() override;
    void handleevent(SDL_Event* event) override;

    // void keyinput();

    void build_house(const int x, const int y);
};
