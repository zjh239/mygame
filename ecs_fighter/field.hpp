//
#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <entt/entt.hpp>

#include <vector>
#include <random>

#include "events.hpp"
import scene;

class Field : public Scene{

    entt::registry reg;
    entt::dispatcher eventbus;

    entt::entity player;

    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;

    SDL_Texture* enemy_tex=nullptr;
    SDL_Texture* bullet_tex=nullptr;
    std::vector<SDL_Texture*> player_tex;
public:
    // Field(){};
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
