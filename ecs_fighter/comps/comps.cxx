module;

#include <map>

export module comps;

export namespace comps{

struct Live{
    int hp;
};

struct Movable{
    float x,y,dx,dy;
};

struct Weapon{
    int cd;
    int last_shoot;
};

struct Explosive{
    int damage;
};

// struct Texture{
//     SDL_Texture* texture=nullptr;
//     SDL_FRect rect;
// };

std::map<int, Live> hp_list;
std::map<int, Movable> pos_list;
std::map<int, Weapon> wp_list;
std::map<int, Explosive> bullet_list;

}
