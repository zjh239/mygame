//
#include "game.hpp"

#include <SDL3_image/SDL_image.h>

import city;

Game::Game() {}

Game::~Game() {}

void Game::run() {
    while (isrunning_) {
        lastTime = SDL_GetTicks();

        SDL_Event event;
        handleevent(&event);

        update();
        render();

        currentTime = SDL_GetTicks();
        float deltaTime = currentTime - lastTime;

        if (deltaTime < FIXED_TIMESTEP) {
            SDL_Delay(FIXED_TIMESTEP - deltaTime);
            deltaTime = deltaTime / 1000.0f;
        } else {
            deltaTime = 1000.0f;
        }
    }
}

void Game::init() {
    bus_.bind([this](SceneID next){this->changescene(next);});

    engine_ = new Engine;
    engine_->init();

    scene_ = create_scene(SceneID::Field);
    scene_->init(engine_->getrenderer());
}

void Game::clean() {
    engine_->quit();
}

void Game::changescene(SceneID id) {
    if (scene_) {
        scene_->clean();
    }

    scene_ = create_scene(id);
    scene_->init(engine_->getrenderer());
}

auto Game::create_scene(SceneID id) -> std::unique_ptr<Scene>{
    switch (id) {
        case SceneID::City: return std::make_unique<City>(bus_);
        case SceneID::Field: return std::make_unique<Field>(bus_);
        default:
            return nullptr;
    }
}

void Game::handleevent(SDL_Event* event) {
    while (SDL_PollEvent(event)) {
        if (event->type == SDL_EVENT_QUIT) {
            isrunning_ = false;
            return;
        }

        if (scene_) scene_->handleevent(event);
    }
}

void Game::update() {
    if (scene_) scene_->update();
}

void Game::render() {
    SDL_RenderClear(engine_->getrenderer());
    if (scene_) scene_->render(engine_->getrenderer());
    SDL_RenderPresent(engine_->getrenderer());
}
