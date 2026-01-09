module;

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>

export module engine;

import animation;
import time;
import vars;

export {

using m_renderer = SDL_Renderer;

}

export class Engine{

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
        //     SDL_Log("Failed to init: %s", SDL_GetError());
        //     return;
        // }

        int count = SDL_GetNumRenderDrivers();
        for (int i = 0; i < count; ++i) {
            const char* name = SDL_GetRenderDriver(i);
            SDL_Log("Render driver[%d]: %s", i, name);
        }

        SDL_CreateWindowAndRenderer("Test Title", screen_w, screen_h, SDL_WINDOW_RESIZABLE, &window_, &renderer_);
        if (!window_ || !renderer_) {
            SDL_Log("Failed to create window or renderer: %s", SDL_GetError());
            return;
        }

        SDL_SetRenderDrawColor(renderer_, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer_);
        SDL_RenderPresent(renderer_);


        // lastTime = SDL_GetPerformanceCounter();
        // frequency = SDL_GetPerformanceFrequency();

    };

    void update(){
        SDL_Event event;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                isrunning=false;
            }
        }

        SDL_SetRenderDrawColor(renderer_, 0,0,0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer_);

        // for(auto& tt: tex){
        //     tt.draw(50,50,500,300);
        //     tt.render(renderer_);
        // }

        SDL_RenderPresent(renderer_);
        // return true;
    };

    void quit(){
        std::cout<<"Game engine deconstructed in quiting."<<std::endl;
        SDL_DestroyRenderer(renderer_);
        SDL_DestroyWindow(window_);
        SDL_Quit();
    };

    SDL_Window* getwindow(){return window_;};
    SDL_Renderer* getrenderer(){return renderer_;};

    bool isrunning=true;

private:

    // Engine(const Engine&) = delete;
    // Engine& operator=(const Engine&)=delete;

    SDL_Window* window_;

    SDL_Renderer* renderer_;

};
