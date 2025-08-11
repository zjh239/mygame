module;
#include <SDL3/SDL.h>

export module object;

export struct Player{
    SDL_Texture* texture=nullptr;
    SDL_FPoint pos={0,0};
    int w=0;
    int h=0;
};
