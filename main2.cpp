// #include "/usr/include/SDL2/SDL.h"
#include <SDL2/SDL.h>
#include <iostream>

#include "ep24.h"

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

int main(int argc, char *argv[]){

    SDL_Window *window = NULL;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Test Title",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = NULL;
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (window == NULL){
        printf("Cannot open window: %s\n", SDL_GetError());
    };

    std::vector<textureRect> rects;
    for (auto i = 0; i<10;i++){
        rects.push_back(rect(renderer, "logo.bmp"));
    }

    bool gameIsRunning = true;
    while(gameIsRunning){
        SDL_Event event;

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_QUIT){
                gameIsRunning=false;
            }
        }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 5, 5, 100, 120);
        SDL_RenderClear(renderer);

        rect.setRectProperties(50,50,150,150);
        rect.Render(renderer);

        SDL_RenderPresent(renderer);
    }

    // SDL_DestroyTexture(texture);

    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
