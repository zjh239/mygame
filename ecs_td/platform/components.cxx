//
module;
#include <SDL3_image/SDL_image.h>
#include <string>
#include <vector>

export module components;

export import components.building;

export {

struct Position{
    float x,y;
};

struct Velocity{
    float dx,dy;
};

struct Size{
    int w,h;
};

struct Texture{
    // std::string file;
    SDL_Texture* texture;
};

struct Rectangle{
    float x, y, w, h;
};

struct Preselect{};

struct Animator{
    int tot;
    int cur;
    std::vector<SDL_Texture*> texture_list;
};

struct Speed{
    float v;
};

struct Fire{
    int lastfire, cooldown;
};

struct Damage{
    int damage;
};

struct Health{
    int hp;
};
}
