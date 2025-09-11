module;

#include <SDL3/SDL.h>
#include <iostream>
#include <SDL3_image/SDL_image.h>

export module game;

import city;
import scene;
import engine;

export class Game{
public:

    Game(){};
    ~Game(){
        clean();
    };

    void run(){
        while(m_isrunning){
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
        m_engine=new Engine;

        m_engine->init();
        m_scene = new City;
        m_scene->init(m_engine->getrenderer());

    };

    void clean(){
        m_engine->quit();
    };

    void changescene(Scene* scene){
        if (m_scene != nullptr){
            m_scene->clean();
            delete m_scene;
        }
        m_scene = scene;
        m_scene->init(m_engine->getrenderer());
    };

    void handleevent(SDL_Event* event){

        while(SDL_PollEvent(event)){
            if(event->type == SDL_EVENT_QUIT){
                m_isrunning=false;
                return;
            }

            m_scene->handleevent(event);
        }
    };

    void update(){
        m_scene->update();
    };

    void render(){
        SDL_RenderClear(m_engine->getrenderer());

        m_scene->render(m_engine->getrenderer());

        SDL_RenderPresent(m_engine->getrenderer());
    };

    // SDL_Window* getwindow(){return m_window;};
    // SDL_Renderer* getrenderer(){return m_renderer;};
private:

    bool m_isrunning = true;
    Scene* m_scene=nullptr;
    Engine* m_engine=nullptr;

    int lastTime;
    int currentTime;
    int frequency;
    const float FIXED_TIMESTEP = 1000.0f / 24.0f;

    // Game(const Game&) = delete;
    // Game& operator=(const Game&)=delete;

};
