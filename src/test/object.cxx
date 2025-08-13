module;
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <format>
#include <vector>

export module object;

export struct Object{
    SDL_Texture* texture=nullptr;
    SDL_FPoint pos={0,0};
    int w=0;
    int h=0;

    void render(SDL_Renderer* renderer){
        SDL_FRect a={pos.x, pos.y,
            static_cast<float>(w), static_cast<float>(h)};
        SDL_RenderTexture(renderer, texture, NULL, &a);
    };
};

export struct Player : Object{

    int frame=0;
    int lastshoottime=0;
    const int cooldown=500;
    std::vector<SDL_Texture*> frames;

    void init(SDL_Renderer* renderer){
        for (int i = 1; i <= 50; ++i) {
            std::string path = std::format("../resources/fire/fire_{:05d}.png", i);
            SDL_Texture* tex = IMG_LoadTexture(renderer, path.c_str());
            if (!tex) {
                SDL_Log("Failed to load ", SDL_GetError());
                break;
            }
            frames.push_back(tex);
        }
        texture = frames.at(frame);
    };
};

export struct PlayerBullet : Object{
};

export struct Enemy : Object{
    int lastshoottime=0;
    const int cooldown=5000;
};

export struct EnemyBullet : Object{
    SDL_FPoint vel={0,0};
};
