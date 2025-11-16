module;

#include <vector>
#include <iostream>

export module ecs;

import comps;

export namespace ecs{

std::vector<int> ent_id;

class Ecs{

public:
auto regis() -> int{
    int k = ent_id.size();
    ent_id.push_back(k);
    std::cout<<"Entity created with ID "<<k<<std::endl;
    return k;
};

auto add_hp(int id) -> void{
    comps::Live t;
    t.hp = 1;
    comps::hp_list[id] = t;
};

auto add_pos(int id) -> void{
    comps::Movable t;
    t.x = 1;
    t.y = 0;
    t.dx = 0;
    t.dy = 3;
    comps::pos_list[id] = t;
};

auto add_weapon(int id) -> void{
    comps::Weapon t;
    t.cd = 5000;
    // t.damage = 1;
    t.last_shoot=0;
    comps::wp_list[id] = t;
};

auto add_atk(int id) -> void{
    comps::Explosive t;
    t.damage = 1;
    comps::bullet_list[id] = t;
};

private:

};

auto spawn_enemy(Ecs& m_ecs) -> void{
    if (dis(gen) > 0.01f){return;}
    enemy->pos.x = dis(gen)*(SCREEN_WIDTH-enemy->w);

};

auto shoot() -> void{

};

auto move() -> void{
    for (kk:pos_list){
        kk.x += kk.dx;
        kk.y += kk.dy;
    }
};

auto enemy_hit() -> void{
    for(bb:eb_list){

    }
};

auto player_hit() -> void{
    for(bb:b_list){

    }
};

}
