// g++ -std=c++20 -fmodules-ts -x c++-header -fdirectives-only /usr/include/SDL2/SDL.h -DSDL_cpuinfo_h_
// g++ -std=c++20 -fmodules-ts -x c++-system-header iostream
// g++ -std=c++20 -fmodules-ts cpp20.cpp -lSDL2

#include <iostream>
#include <unordered_map>
#include <SDL3/SDL.h>

import draw;

const int SCREEN_WIDTH = 560;
const int SCREEN_HEIGHT = 600;

int main(int argc, char *argv[]){

    std::cout<<"Compile !!!"<<std::endl;

    SDL_Window *window = NULL;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Test Title",
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_VULKAN
    );

    SDL_Renderer* renderer = nullptr;
    renderer = SDL_CreateRenderer(window, NULL); //-1, SDL_RENDERER_ACCELERATED);

    if (window == NULL){
        printf("Cannot open window: %s\n", SDL_GetError());
    };

    textureRect rec(renderer, "../resources/logo.bmp");

    bool gameIsRunning = 1;
    while(gameIsRunning){
        SDL_Event event;

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_EVENT_QUIT){
                gameIsRunning = 0;
            }

            SDL_SetRenderDrawColor(renderer, 0,0,0, SDL_ALPHA_OPAQUE);
            SDL_RenderClear(renderer);

            rec.setRectProperties(50,50,250,250);
            rec.Render(renderer);

            SDL_RenderPresent(renderer);
        }

    }

    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
