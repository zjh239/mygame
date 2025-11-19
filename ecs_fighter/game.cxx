module;

#include <SDL3/SDL.h>
#include <iostream>
#include <SDL3_image/SDL_image.h>

#include "field.hpp"

export module game;

import city;
import scene;
import engine;

export class Game{

    bool isrunning_ = true;
    Scene* scene_=nullptr;
    Engine* engine_=nullptr;

    int lastTime;
    int currentTime;
    int frequency;
    const float FIXED_TIMESTEP = 1000.0f / 24.0f;

    // Game(const Game&) = delete;
    // Game& operator=(const Game&)=delete;

public:

    Game(){};
    ~Game(){};

    void run(){
        while(isrunning_){
            lastTime = SDL_GetTicks();

            SDL_Event event;
            handleevent(&event);

            update();

            render();

            currentTime = SDL_GetTicks();
            float deltaTime = currentTime - lastTime;

            if (deltaTime < FIXED_TIMESTEP){
                SDL_Delay(FIXED_TIMESTEP - deltaTime);
                deltaTime = deltaTime / 1000.0f;
            }else{
                deltaTime = 1000.0f;
            }

        };
    };

    void init(){
        engine_=new Engine;

        engine_->init();
        scene_ = new Field;
        scene_->init(engine_->getrenderer());

    };

    void clean(){
        engine_->quit();
    };

    void changescene(Scene* scene){
        if (scene_ != nullptr){
            scene_->clean();
            delete scene_;
        }
        scene_ = scene;
        scene_->init(engine_->getrenderer());
    };

    void handleevent(SDL_Event* event){

        while(SDL_PollEvent(event)){
            if(event->type == SDL_EVENT_QUIT){
                isrunning_=false;
                return;
            }

            scene_->handleevent(event);
        }
    };

    void update(){
        scene_->update();
    };

    void render(){
        SDL_RenderClear(engine_->getrenderer());

        scene_->render(engine_->getrenderer());

        SDL_RenderPresent(engine_->getrenderer());
    };

    // SDL_Window* getwindow(){return m_window;};
    // SDL_Renderer* getrenderer(){return m_renderer;};
    
};
