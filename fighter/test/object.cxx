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

    SDL_FRect rect;

    void render(SDL_Renderer* renderer){
        rect={pos.x, pos.y,
            static_cast<float>(w), static_cast<float>(h)};
        SDL_RenderTexture(renderer, texture, NULL, &rect);
    };
};

export struct Player : Object{
    int health=4;
    int speed=20;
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

export struct Bullet : Object{
    int damage=1;
};

export struct Enemy : Object{
    int health=1;
    int lastshoottime=0;
    const int cooldown=5000;
};

export struct EnemyBullet : Bullet{
    SDL_FPoint vel={0,0};
};

struct Live{
    size_t health=0;
};

struct Movable{
    float pos = {0.0, 0.0};
    size_t speed=0;
};

struct Texture{
    SDL_Texture* texture=nullptr;
    SDL_FRect rect;
};

struct Player: public Entity{
    Live live;

}
