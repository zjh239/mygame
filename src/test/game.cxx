module;

#include <iostream>
#include <SDL3/SDL.h>

export module game;

import eventManager;

export class Game{;
public:
    Game(){
        std::cout<<"Game constructed."<<std::endl;
    };
    ~Game(){
        std::cout<<"Game deconstructed."<<std::endl;
    };

    void init(){

        int count = SDL_GetNumRenderDrivers();
        for (int i = 0; i < count; ++i) {
            const char* name = SDL_GetRenderDriver(i);
            SDL_Log("Render driver[%d]: %s", i, name);
        }

        SDL_Init(SDL_INIT_VIDEO);

        main_window = SDL_CreateWindow(
            "Test Title",
            SCREEN_WIDTH,
            SCREEN_HEIGHT,
            SDL_WINDOW_VULKAN);

        main_renderer = SDL_CreateRenderer(main_window, nullptr);

        if (main_window == nullptr){
            printf("Cannot open window: %s\n", SDL_GetError());
        };
    };

    bool update(){
        SDL_Event event;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                // isrunning = 0;
                return false;
            }
        }

        SDL_SetRenderDrawColor(main_renderer, 0,0,0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(main_renderer);

        SDL_RenderPresent(main_renderer);
        return true;
    };

    void quit(){
        SDL_DestroyRenderer(main_renderer);
        SDL_DestroyWindow(main_window);
        SDL_Quit();
    };

private:

    SDL_Window* main_window = nullptr;

    SDL_Renderer* main_renderer = nullptr;

    const int SCREEN_WIDTH = 1200;
    const int SCREEN_HEIGHT = 900;
};
