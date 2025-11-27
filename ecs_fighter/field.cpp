#include "field.hpp"

#include <spdlog/spdlog.h>


#include "systems.hpp"
import object;
import vars;
import animation;
import components;

void Field::init(SDL_Renderer* renderer){

    std::random_device seed;
    gen = std::mt19937(seed());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    float r = dis(gen);

    // Connect signals and functions

    eventbus.sink<hitEvent>().connect<&Field::onBulletHit>(*this);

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
    reg.emplace<Speed>(player, 8);

    reg.emplace<Animator>(player, 49, 0, player_tex);

    reg.emplace<Texture>(player, player_tex.at(0));

    enemy_tex = IMG_LoadTexture(renderer, "../resources/fishingboat/fboat_00020.png");
    bullet_tex = IMG_LoadTexture(renderer, "../resources/gui/empire_panels_00025.png");
};
void Field::update(){
    spawnenemy();
    enemymove();
    keyinput();
    firesystem();
};

void Field::render(SDL_Renderer* renderer){
    // For animations, update frame first.
    auto view_1 = reg.view<Texture, Animator>();
    view_1.each([](auto& tex, auto& ani){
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

    reg.emplace<Fire>(enemy, 0, 5000);

    auto& pp = reg.get<Position>(enemy);
    spdlog::info("Enemy generated at pos: {} {}", pp.x, pp.y);

};

auto Field::enemymove() -> void{
    auto view = reg.view<Position, Velocity>();
    view.each([](auto& pos, const auto& vel){
        pos.x += vel.dx;
        pos.y += vel.dy;
    });
};

auto Field::firesystem() -> void{
    int c_time = SDL_GetTicks();
    auto view = reg.view<Fire, Position>();
    auto& pp = reg.get<Position>(player);

    for (auto entity: view){
        auto& fire = reg.get<Fire>(entity);
        auto& pos = reg.get<Position>(entity);

        if (c_time - fire.lastfire > fire.cooldown){
            fire.lastfire = c_time;
            entt::entity bullet = reg.create();

            float k = (pp.x - pos.x)/(pp.y - pos.y);
            float dy = 8/std::sqrt(1+k*k);
            float dx = 8/std::sqrt(1+1/(k*k));

            reg.emplace<Position>(bullet, pos.x, pos.y);
            reg.emplace<Size>(bullet, 40, 60);
            reg.emplace<Velocity>(bullet, dx, dy);
            reg.emplace<Texture>(bullet, bullet_tex);
            spdlog::info("Bullet generated with direction {}, {}", dx, dy);
        }
    }

    // view.each([](auto& fire, const auto& pos){
    //     if (fire.lastfire > fire.cooldown){
    //         fire.lastfire = 0;
    //         entt::entity bullet = reg.create();
    //
    //         auto& pp = reg.get<Position>(player);
    //         float dx = pp.x - pos.x;
    //         float dy = pp.y - pos.y;
    //         reg.emplace<Position>(bullet, pos.x, pos.y);
    //
    //         reg.emplace<Velocity>(bullet, dx, dy);
    //         // reg.emplace<Texture>
    //     }
    // });

};

void Field::onBulletHit(const hitEvent& ev){
    if (!reg.valid(ev.bullet) || !reg.valid(ev.target)) return;

    auto &dmg = reg.get<Damage>(ev.bullet);

    // Target's health
    auto &hp = reg.get<Health>(ev.target);

    hp.hp -= dmg.damage;
    spdlog::info("Target HP −= {} -> {}", dmg.damage, hp.hp);

    // Destroy bullet
    reg.destroy(ev.bullet);

    // If target dies
    if (hp.hp <= 0) {
        spdlog::info("Enemy shoot to death!");
        reg.destroy(ev.target);
    }
};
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

