#include "field.hpp"

#include <spdlog/spdlog.h>

import object;
import vars;
import animation;
import components;

void Field::init(SDL_Renderer* renderer){

    std::random_device seed;
    gen = std::mt19937(seed());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    float r = dis(gen);

    // Texture of the scene should be loaded at initializing.
    for (int i = 1; i <= 50; ++i) {
        SDL_Texture* tex = IMG_LoadTexture(renderer, std::format("../resources/fire/fire_{:05d}.png", i).c_str());
        if (!tex) {
            SDL_Log("Failed to load ", SDL_GetError());
            break;
        }
        player_tex.push_back(tex);
    }

    player = reg.create();
    reg.emplace<Size>(player, 200, 200);
    reg.emplace<Position>(player, screen_w/2.0, screen_h-200);
    // Vel of player is not actual vel, but something else.
    reg.emplace<Speed>(player, 4);

    reg.emplace<Animator>(player, 49, 0, player_tex);

    reg.emplace<Texture>(player, player_tex.at(0));

    enemy_tex = IMG_LoadTexture(renderer, "../resources/fishingboat/fboat_00020.png");
};
void Field::update(){
    spawnenemy();
    enemymove();
    keyinput();
};

void Field::render(SDL_Renderer* renderer){
    // For animations, update frame first.
    auto view1 = reg.view<Texture, Animator>();
    view1.each([](auto& tex, auto& ani){
        ani.cur = (ani.cur < ani.tot) ? ani.cur + 1 : 0;
        tex.texture = ani.texture_list.at(ani.cur);
    });
    //
    auto view = reg.view<Texture, Position, Size>();
    view.each([renderer](const auto& tex, const auto& pos, const auto& size){
        SDL_FRect rect={pos.x, pos.y,
            static_cast<float>(size.w), static_cast<float>(size.h)};
        SDL_RenderTexture(renderer, tex.texture, NULL, &rect);
    });
};

void Field::clean(){};
void Field::handleevent(SDL_Event* event){};
void Field::keyinput(){
    auto& pos = reg.get<Position>(player);
    auto& speed = reg.get<Speed>(player);
    auto keystate = SDL_GetKeyboardState(NULL);
        if(keystate[SDL_SCANCODE_W]){
            pos.y -=speed.v;
        }
        if(keystate[SDL_SCANCODE_S]){
            pos.y +=speed.v;
        }
        if(keystate[SDL_SCANCODE_A]){
            pos.x -=speed.v;
        }
        if(keystate[SDL_SCANCODE_D]){
            pos.x +=speed.v;
        }

        // if(player.pos.x<0){player.pos.x=0;}
        // if(player.pos.x>screen_w-player.w){player.pos.x=screen_w-player.w;}
        // if(player.pos.y<0){player.pos.y=0;}
        // if(player.pos.x>screen_h-player.h){player.pos.x=screen_h-player.h;}
};

void Field::spawnenemy(){
    if (dis(gen) > 0.01f){return;}

    entt::entity enemy = reg.create();
    reg.emplace<Size>(enemy, 200, 200);
    reg.emplace<Position>(enemy, dis(gen)*(screen_w-200), 0);
    reg.emplace<Velocity>(enemy, 0.0, 3.0);

    reg.emplace<Texture>(enemy, enemy_tex);

    auto& pp = reg.get<Position>(enemy);
    spdlog::info("Enemy generated at pos: {} {}", pp.x, pp.y);

};

auto Field::enemymove() -> void{
    int c_time = SDL_GetTicks();
    auto view = reg.view<Position, Velocity>();
    view.each([](auto& pos, const auto& vel){
        pos.x += vel.dx;
        pos.y += vel.dy;
    });

    // should not be here.
    // auto view = reg.view<Position>();
    // view.each([](auto& pos){
    //     if(pos.y > screen_h){
    //
    //     }
    // });
        // for(auto it=enemy_list.begin(); it!=enemy_list.end();){
        //     auto kk = *it;
        //     kk->pos.y += 3;
        //     if(kk->pos.y > screen_h){
        //         delete kk;
        //         it = enemy_list.erase(it);
        //         SDL_Log("Enemy removed.");
        //     }else if(kk->health<0){
        //         delete kk;
        //         it = enemy_list.erase(it);
        //         SDL_Log("Enemy killed.");
        //     }else if(!isdead && SDL_HasRectIntersectionFloat(&kk->rect, &player.rect)){
        //         player.health -= 1;
        //         delete kk;
        //         it = enemy_list.erase(it);
        //         SDL_Log("Enemy crashed.");
        //     }else{
        //         if (!isdead && c_time-kk->lastshoottime > kk->cooldown){
        //             enemyshoot(kk);
        //             kk->lastshoottime = c_time;
        //         }
        //         ++it;
        //     }
        // }
};
