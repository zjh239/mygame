//system.cpp
#include "systems.hpp"

import components;

void anim_proceed(entt::registry& reg){
    auto view_1 = reg.view<Texture, Animator>();
    view_1.each([](auto& tex, auto& ani){
        ani.cur = (ani.cur < ani.tot) ? ani.cur + 1 : 0;
        tex.texture = ani.texture_list.at(ani.cur);
    });
};
