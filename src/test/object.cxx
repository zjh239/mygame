module;
#include <SDL3/SDL.h>

#include <vector>

export module object;

export struct Player{
    SDL_Texture* texture=nullptr;
    SDL_FPoint pos={0,0};
    int w=0;
    int h=0;

    int frame=0;
    int lastshoottime=0;
    const int cooldown=500;
    std::vector<SDL_Texture*> frames;
};

export struct PlayerBullet{
    SDL_Texture* texture=nullptr;
    SDL_FPoint pos={0,0};
    int w=0;
    int h=0;
};
