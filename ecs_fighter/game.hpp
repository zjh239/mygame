//
#pragma once

#include <memory>
#include <SDL3/SDL.h>

#include "field.hpp"
// #include "engine.hpp"
// #include "scenebus.hpp"
// #include "city.hpp"   // For City scene

import scene;
import engine;
import scenebus;

class Game {
public:
    Game();
    ~Game();

    void run();
    void init();
    void clean();
    void changescene(SceneID id);

private:
    SceneBus bus_;
    bool isrunning_ = true;
    std::unique_ptr<Scene> scene_;
    Engine* engine_ = nullptr;

    int lastTime;
    int currentTime;
    int frequency;
    const float FIXED_TIMESTEP = 1000.0f / 24.0f;

    std::unique_ptr<Scene> create_scene(SceneID id);

    void handleevent(SDL_Event* event);
    void update();
    void render();
};
