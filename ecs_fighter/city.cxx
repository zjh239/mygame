module;
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <list>
#include <random>
#include <typeinfo>

export module city;
import scene;
import object;
import vars;
import animation;

export class City: public Scene{
public:
    // City()=default;
    City() {};

    virtual ~City()=default;

    void init(SDL_Renderer* renderer) override{

        std::random_device seed;
        gen = std::mt19937(seed());
        dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

        float r = dis(gen);

        player.init(renderer);

        if(player.texture == nullptr){
            SDL_Log("Failed to create texture: %s", SDL_GetError());
        }

        // SDL_QueryTexture(player.texture, NULL, NULL, &player.w, &player.h);
        player.w=200;
        player.h=200;
        player.pos.x=(SCREEN_WIDTH-(float)player.w)/2.0;
        player.pos.y=SCREEN_HEIGHT-(float)player.h;

        // Init templates.
        bullettemplate.texture = IMG_LoadTexture(renderer, "../resources/gui/paneling_00606.png");
        bullettemplate.w=40;
        bullettemplate.h=60;

        enemytemplate.texture = IMG_LoadTexture(renderer, "../resources/fishingboat/fboat_00020.png");
        enemytemplate.w=200;
        enemytemplate.h=200;

        enemybullettemplate.texture = IMG_LoadTexture(renderer, "../resources/gui/empire_panels_00025.png");
        enemybullettemplate.w=40;
        enemybullettemplate.h=60;

    };

    void update() override{

        if(player.health < 0){isdead=true;SDL_Log("You die!");}
        if(!isdead){
            keyinput();
        }
        bulletmove();
        spawnenemy();
        enemymove();
        enemybulletmove();
    };

    void render(SDL_Renderer* renderer) override{

        // RenderEvent test;
        // renderbus.publish(test);

        renderbullet(renderer);
        renderenemy(renderer);
        renderenemybullet(renderer);

        if(!isdead){
            player.render(renderer);
            player.frame = (player.frame < 49) ? player.frame + 1 : 0;
            player.texture = player.frames.at(player.frame);
        }


    };

    void clean() override{
        for(auto& kk:bullet_list){
            if(kk!=nullptr){delete kk;}
        }
        bullet_list.clear();

        for(auto& kk:enemy_list){
            if(kk!=nullptr){delete kk;}
        }
        enemy_list.clear();

        for(auto& kk:enemybullet_list){
            if(kk!=nullptr){delete kk;}
        }
        enemybullet_list.clear();
    };

    void handleevent(SDL_Event* event) override {

    };

    void keyinput(){

        auto keystate = SDL_GetKeyboardState(NULL);
        if(keystate[SDL_SCANCODE_W]){
            player.pos.y -=player.speed;
        }
        if(keystate[SDL_SCANCODE_S]){
            player.pos.y +=player.speed;
        }
        if(keystate[SDL_SCANCODE_A]){
            player.pos.x -=player.speed;
        }
        if(keystate[SDL_SCANCODE_D]){
            player.pos.x +=player.speed;
        }

        if(player.pos.x<0){player.pos.x=0;}
        if(player.pos.x>SCREEN_WIDTH-player.w){player.pos.x=SCREEN_WIDTH-player.w;}
        if(player.pos.y<0){player.pos.y=0;}
        if(player.pos.x>SCREEN_HEIGHT-player.h){player.pos.x=SCREEN_HEIGHT-player.h;}

        if(keystate[SDL_SCANCODE_J]){
            int c_time = SDL_GetTicks();
            if(c_time-player.lastshoottime > player.cooldown){
                playershoot();
                player.lastshoottime = c_time;
            }
        }
    };

    void playershoot(){
        auto bullet = new Bullet(bullettemplate);
        bullet->pos.x = player.pos.x+player.w/2 - bullet->w/2;
        bullet->pos.y = player.pos.y;
        bullet_list.push_back(bullet);
    };

    void bulletmove(){
        for(auto it=bullet_list.begin(); it!=bullet_list.end();){
            auto kk = *it;
            kk->pos.y -= 5;
            if(kk->pos.y < -60){
                delete kk;
                it = bullet_list.erase(it);
                SDL_Log("Bullet removed.");
            }else if(bullethit(kk)){
                delete kk;
                it = bullet_list.erase(it);
                SDL_Log("Bullet hit.");
            }else{
                ++it;
            }
        }
    };

    bool bullethit(Bullet* bullet){
        for (auto& ee:enemy_list){
            if(SDL_HasRectIntersectionFloat(&ee->rect, &bullet->rect)){
                // trigger event
                ee->health -= bullet->damage;
                return true;
            };
        }
        return false;
    };

    void renderbullet(SDL_Renderer* renderer){
        for(auto& kk:bullet_list){
            kk->render(renderer);
        }
    };

    void spawnenemy(){
        if (dis(gen) > 0.01f){return;}
        Enemy* enemy= new Enemy(enemytemplate);
        enemy->pos.x = dis(gen)*(SCREEN_WIDTH-enemy->w);
        enemy->pos.y = 0;
        enemy_list.push_back(enemy);
    };

    void enemymove(){
        int c_time = SDL_GetTicks();
        for(auto it=enemy_list.begin(); it!=enemy_list.end();){
            auto kk = *it;
            kk->pos.y += 3;
            if(kk->pos.y > SCREEN_HEIGHT){
                delete kk;
                it = enemy_list.erase(it);
                SDL_Log("Enemy removed.");
            }else if(kk->health<0){
                delete kk;
                it = enemy_list.erase(it);
                SDL_Log("Enemy killed.");
            }else if(!isdead && SDL_HasRectIntersectionFloat(&kk->rect, &player.rect)){
                player.health -= 1;
                delete kk;
                it = enemy_list.erase(it);
                SDL_Log("Enemy crashed.");
            }else{
                if (!isdead && c_time-kk->lastshoottime > kk->cooldown){
                    enemyshoot(kk);
                    kk->lastshoottime = c_time;
                }
                ++it;
            }
        }
    };

    void enemyshoot(Enemy* enemy){
        // reg_.create(bullet);
        // reg_.emplace<Position>(bullet, 0.0f, 0.0f);
        // compute vel. direction.
        // reg_.emplace<Velocity>(bullet,)


        auto bullet = new EnemyBullet(enemybullettemplate);
        bullet->pos.x = enemy->pos.x+enemy->w/2 - bullet->w/2;
        bullet->pos.y = enemy->pos.y+enemy->h-bullet->h;
        float distance = sqrt((player.pos.x - enemy->pos.x)*(player.pos.x - enemy->pos.x)
        +(player.pos.y - enemy->pos.y)*(player.pos.y - enemy->pos.y));

        bullet->vel.x = (player.pos.x - enemy->pos.x)/distance;
        bullet->vel.y = (player.pos.y - enemy->pos.y)/distance;
        enemybullet_list.push_back(bullet);
    };

    void enemybulletmove(){
        // auto view = reg_.view<Position, Velocity>();
        //
        // view.each([](const auto& pos, const auto& vel){
        //     pos.x += vel.dx;
        //     pos.y += vel.dy;
        //     spdlog::info("Entity pos change: {} {}", pos.x, pos.y);
        // });

        for(auto it=enemybullet_list.begin(); it!=enemybullet_list.end();){
            auto kk = *it;
            kk->pos.x += 5*kk->vel.x;
            kk->pos.y += 5*kk->vel.y;
            if(kk->pos.x < -60 ||
                kk->pos.x > SCREEN_WIDTH+60 ||
                kk->pos.y < -60 ||
                kk->pos.y > SCREEN_HEIGHT+60
            ){
                delete kk;
                it = enemybullet_list.erase(it);
                SDL_Log("Enemy bullet removed.");
            }else if(!isdead && SDL_HasRectIntersectionFloat(&kk->rect, &player.rect)){
                player.health -= kk->damage;
                delete kk;
                it = enemybullet_list.erase(it);
                SDL_Log("Enemy bullet hit.");
            }else{
                ++it;
            }
        }
    }

    void renderenemy(SDL_Renderer* renderer){
        for(auto& kk:enemy_list){
            kk->render(renderer);
        }
    };

    void renderenemybullet(SDL_Renderer* renderer){
        for(auto& kk:enemybullet_list){
            kk->render(renderer);
        }
    }
private:
    Player player;
    Bullet bullettemplate;
    Enemy enemytemplate;
    EnemyBullet enemybullettemplate;

    bool isdead=false;

    std::list<Bullet*> bullet_list;
    std::list<Enemy*> enemy_list;
    std::list<EnemyBullet*> enemybullet_list;

    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
};
