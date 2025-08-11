module;

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>

export module engine;

import animation;
import time;

export class Engine{;
public:
    Engine(){
        std::cout<<"Game engine constructed."<<std::endl;
    };
    ~Engine(){
        std::cout<<"Game engine deconstructed."<<std::endl;
    };

    void init(){


        SDL_Init(SDL_INIT_VIDEO);

        // if(SDL_Init(SDL_INIT_VIDEO) != 0){
            // SDL_Log("Failed to init: %s", SDL_GetError());
            // return;
        // }

        int count = SDL_GetNumRenderDrivers();
        for (int i = 0; i < count; ++i) {
            const char* name = SDL_GetRenderDriver(i);
            SDL_Log("Render driver[%d]: %s", i, name);
        }

        main_window = SDL_CreateWindow("Test Title", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE);
        if (!main_window) {
            SDL_Log("Failed to create window: %s", SDL_GetError());
            return;
        }

        main_renderer = SDL_CreateRenderer(main_window, nullptr);
        if (!main_renderer) {
            SDL_Log("Failed to create renderer: %s", SDL_GetError());
            return;
        }

        SDL_SetRenderDrawColor(main_renderer, 0,0,0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(main_renderer);
        SDL_RenderPresent(main_renderer);

        lastTime = SDL_GetPerformanceCounter();
        frequency = SDL_GetPerformanceFrequency();

    };

    void update(){
        SDL_Event event;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                isrunning=false;
            }
        }

        SDL_SetRenderDrawColor(main_renderer, 0,0,0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(main_renderer);

        currentTime = SDL_GetPerformanceCounter();
        float deltaTime = (currentTime - lastTime) / (float)frequency;
        lastTime = currentTime;

        if (deltaTime < 1.0f){
            SDL_Delay((1.0f - deltaTime)*1000);
        }

        // for(auto& tt: tex){
        //     tt.draw(50,50,500,300);
        //     tt.render(main_renderer);
        // }

        SDL_RenderPresent(main_renderer);
        // return true;
    };

    void quit(){
        std::cout<<"Game engine deconstructed in quiting."<<std::endl;
        SDL_DestroyRenderer(main_renderer);
        SDL_DestroyWindow(main_window);
        SDL_Quit();
    };

    SDL_Window* getwindow(){return main_window;};
    SDL_Renderer* getrenderer(){return main_renderer;};

    bool isrunning=true;

    int getwindow_w(){ return SCREEN_WIDTH; };

    int getwindow_h(){ return SCREEN_HEIGHT; };

private:

    // Engine(const Engine&) = delete;
    // Engine& operator=(const Engine&)=delete;

    int lastTime;
    int currentTime;
    int frequency;
    const float FIXED_TIMESTEP = 1.0f / 60.0f;

    SDL_Window* main_window;

    SDL_Renderer* main_renderer;

    const int SCREEN_WIDTH = 1800;
    const int SCREEN_HEIGHT = 900;
};
