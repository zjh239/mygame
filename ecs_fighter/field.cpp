#include "field.hpp"

#include <spdlog/spdlog.h>

#include "systems.hpp"

import object;
import vars;
import components;
import scenebus;
import resource_manager;

void Field::init(SDL_Renderer* renderer){

    camera = new Camera;
    camera->x = 0.0;
    camera->y = 0.0;
    camera->w = 0.0;
    camera->h = 0.0;
    camera->zoom = 1.0;

    std::random_device seed;
    gen = std::mt19937(seed());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    float r = dis(gen);

    // Connect signals and functions

    eventbus_.sink<hitEvent>().connect<&Field::onBulletHit>(*this);

    std::string path;

    path = "../resources/fishingboat/fboat_00020.png";
    enemy_tex = load_texture(renderer, path);

    path = "../resources/gui/empire_panels_00025.png";
    bullet_tex = load_texture(renderer, path);

    // Texture of the scene should be loaded at initializing.
    for (int i = 1; i <= 50; ++i) {
        path = std::format("../resources/fire/fire_{:05d}.png", i);
        SDL_Texture* tex = load_texture(renderer, path.c_str());
        player_tex.push_back(tex);
    }

    player = reg_.create();
    reg_.emplace<Size>(player, 200, 200);
    reg_.emplace<Position>(player, screen_w/2.0, screen_h-200);
    // Vel of player is not actual vel, but something else.
    reg_.emplace<Speed>(player, 8);
    reg_.emplace<Animator>(player, 49, 0, player_tex);
    reg_.emplace<Texture>(player, player_tex.at(0));

};

void Field::update(){
    spawnenemy();
    enemymove();
    firesystem();
    // if (sc) break;
    keyinput();
    if (sc){
        spdlog::critical("Starting scene change.");
        clean();
        bus.emitSignal(SceneID::City);
    }
};

void Field::render(SDL_Renderer* renderer){
    // For animations, update frame first.
    auto view_1 = reg_.view<Texture, Animator>();
    view_1.each([](auto& tex, auto& ani){
        ani.cur = (ani.cur < ani.tot) ? ani.cur + 1 : 0;
        tex.texture = ani.texture_list.at(ani.cur);
    });
    //
    auto view = reg_.view<Texture, Position, Size>();
    view.each([renderer, this](const auto& tex, const auto& pos, const auto& size){

        SDL_FRect rect={pos.x - camera->x, pos.y - camera->y,
            static_cast<float>(size.w)*camera->zoom, static_cast<float>(size.h)*camera->zoom};
        SDL_RenderTexture(renderer, tex.texture, NULL, &rect);
    });
};

void Field::clean(){
    reg_.clear();
    eventbus_.disconnect(this);

};
void Field::handleevent(SDL_Event* event){};
void Field::keyinput(){
    auto& pos = reg_.get<Position>(player);
    auto& speed = reg_.get<Speed>(player);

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
        if(keystate[SDL_SCANCODE_UP]){
            //move camera pos.
            camera->y += 5;
        }
        if(keystate[SDL_SCANCODE_DOWN]){
            camera->y -= 5;
        }
        if(keystate[SDL_SCANCODE_LEFT]){
            camera->x -= 5;
        }
        if(keystate[SDL_SCANCODE_RIGHT]){
            camera->x += 5;
        }

        // if(player.pos.x<0){player.pos.x=0;}
        // if(player.pos.x>screen_w-player.w){player.pos.x=screen_w-player.w;}
        // if(player.pos.y<0){player.pos.y=0;}
        // if(player.pos.x>screen_h-player.h){player.pos.x=screen_h-player.h;}
        if(keystate[SDL_SCANCODE_P]){
            sc = true;
        }
};

void Field::spawnenemy(){
    if (dis(gen) > 0.01f){return;}

    entt::entity enemy = reg_.create();
    reg_.emplace<Size>(enemy, 200, 200);
    reg_.emplace<Position>(enemy, dis(gen)*(screen_w-200), 0);
    reg_.emplace<Velocity>(enemy, 0.0, 3.0);

    reg_.emplace<Texture>(enemy, enemy_tex);

    reg_.emplace<Fire>(enemy, 0, 5000);

    auto& pp = reg_.get<Position>(enemy);
    spdlog::info("Enemy generated at pos: {} {}", pp.x, pp.y);

};

auto Field::enemymove() -> void{
    auto view = reg_.view<Position, Velocity>();
    view.each([](auto& pos, const auto& vel){
        pos.x += vel.dx;
        pos.y += vel.dy;
    });
};

auto Field::firesystem() -> void{
    int c_time = SDL_GetTicks();
    auto view = reg_.view<Fire, Position>();
    auto& pp = reg_.get<Position>(player);

    for (auto entity: view){
        auto& fire = reg_.get<Fire>(entity);
        auto& pos = reg_.get<Position>(entity);

        if (c_time - fire.lastfire > fire.cooldown){
            fire.lastfire = c_time;
            entt::entity bullet = reg_.create();

            float k = (pp.x - pos.x)/(pp.y - pos.y);
            float dy = 8/std::sqrt(1+k*k);
            float dx = 8/std::sqrt(1+1/(k*k));  // not okay. negative is ignored.

            reg_.emplace<Position>(bullet, pos.x, pos.y);
            reg_.emplace<Size>(bullet, 40, 60);
            reg_.emplace<Velocity>(bullet, dx, dy);
            reg_.emplace<Texture>(bullet, bullet_tex);
            spdlog::info("Bullet generated with direction {}, {}", dx, dy);
        }
    }

    // view.each([](auto& fire, const auto& pos){
    //     if (fire.lastfire > fire.cooldown){
    //         fire.lastfire = 0;
    //         entt::entity bullet = reg_.create();
    //
    //         auto& pp = reg_.get<Position>(player);
    //         float dx = pp.x - pos.x;
    //         float dy = pp.y - pos.y;
    //         reg_.emplace<Position>(bullet, pos.x, pos.y);
    //
    //         reg_.emplace<Velocity>(bullet, dx, dy);
    //         // reg_.emplace<Texture>
    //     }
    // });

};

void Field::onBulletHit(const hitEvent& ev){
    if (!reg_.valid(ev.bullet) || !reg_.valid(ev.target)) return;

    auto &dmg = reg_.get<Damage>(ev.bullet);

    // Target's health
    auto &hp = reg_.get<Health>(ev.target);

    hp.hp -= dmg.damage;
    spdlog::info("Target HP −= {} -> {}", dmg.damage, hp.hp);

    // Destroy bullet
    reg_.destroy(ev.bullet);

    // If target dies
    if (hp.hp <= 0) {
        spdlog::info("Enemy shoot to death!");
        reg_.destroy(ev.target);
    }
};
    // should not be here.
    // auto view = reg_.view<Position>();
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

