//
#pragma once

#include <vector>
#include <random>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <entt/entt.hpp>

#include "events.hpp"

import scene.map;
import scene.scene;
import camera;

class Field : public Scene{

    entt::registry reg_;
    entt::dispatcher eventbus_;

    entt::entity player;

    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
    bool scene_change = false;    // scene change flag.

    Camera* camera=nullptr;

    SDL_Texture* enemy_tex=nullptr;
    SDL_Texture* bullet_tex=nullptr;
    std::vector<SDL_Texture*> player_tex;
public:
    // Field(){};
    Map* city_map = nullptr;
    using Scene::Scene;
    ~Field(){};

    void init(SDL_Renderer* renderer) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;
    void clean() override;
    void handleevent(SDL_Event* event) override;

    void keyinput();
    void spawnenemy();
    void enemymove();
    void firesystem();

    void onBulletHit(const hitEvent&);
};
