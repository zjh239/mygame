// g++ -std=c++20 -fmodules-ts -x c++-header -fdirectives-only /usr/include/SDL2/SDL.h -DSDL_cpuinfo_h_
// g++ -std=c++20 -fmodules-ts -x c++-system-header iostream
// g++ -std=c++20 -fmodules-ts cpp20.cpp -lSDL2

import <iostream>;
import <SDL2/SDL.h>;

const int SCREEN_WIDTH = 2560;
const int SCREEN_HEIGHT = 1600;

int main(int argc, char *argv[]){

    std::cout<<"Compile !!!"<<std::endl;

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

    bool gameIsRunning = true;
    while(gameIsRunning){
        SDL_Event event;

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_QUIT){
                gameIsRunning=false;
            }
        }

    }

    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
