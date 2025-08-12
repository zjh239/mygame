module;
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <list>
#include <random>

export module city;
import scene;
import object;
import vars;
import animation;

export class City: public Scene{
public:
    City()=default;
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

    };

    void update() override{
        keyinput();
        bulletmove();
        spawnenemy();
        enemymove();
    };

    void render(SDL_Renderer* renderer) override{

        renderbullet(renderer);
        renderenemy(renderer);

        SDL_FRect playerRect={player.pos.x, player.pos.y,
            static_cast<float>(player.w), static_cast<float>(player.h)};
        SDL_RenderTexture(renderer, player.texture, NULL, &playerRect);

        player.frame = (player.frame < 49) ? player.frame + 1 : 0;
        player.texture = player.frames.at(player.frame);

    };

    void clean() override{

    };
    void handleevent(SDL_Event* event) override {

    };

    void keyinput(){
        auto keystate = SDL_GetKeyboardState(NULL);
        if(keystate[SDL_SCANCODE_W]){
            player.pos.y -=1;
        }
        if(keystate[SDL_SCANCODE_S]){
            player.pos.y +=1;
        }
        if(keystate[SDL_SCANCODE_A]){
            player.pos.x -=1;
        }
        if(keystate[SDL_SCANCODE_D]){
            player.pos.x +=1;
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
        auto bullet = new PlayerBullet(bullettemplate);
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
            }else{
                ++it;
            }
        }
    };

    void renderbullet(SDL_Renderer* renderer){
        for(auto& kk:bullet_list){
            SDL_FRect a={kk->pos.x, kk->pos.y,
            static_cast<float>(kk->w), static_cast<float>(kk->h)};
            SDL_RenderTexture(renderer, kk->texture, NULL, &a);
        }
    };

    void spawnenemy(){
        if (dis(gen) > 0.005f){return;}
        Enemy* enemy= new Enemy(enemytemplate);
        enemy->pos.x = dis(gen)*(SCREEN_WIDTH-enemy->w);
        enemy->pos.y = 0;
        enemy_list.push_back(enemy);
    };

    void enemymove(){
        for(auto it=enemy_list.begin(); it!=enemy_list.end();){
            auto kk = *it;
            kk->pos.y += 3;
            if(kk->pos.y > SCREEN_HEIGHT){
                delete kk;
                it = enemy_list.erase(it);
                SDL_Log("Enemy removed.");
            }else{
                ++it;
            }
        }
    };

    void renderenemy(SDL_Renderer* renderer){
        for(auto& kk:enemy_list){
            SDL_FRect a={kk->pos.x, kk->pos.y,
            static_cast<float>(kk->w), static_cast<float>(kk->h)};
            SDL_RenderTexture(renderer, kk->texture, NULL, &a);
        }
    };
private:
    Player player;
    PlayerBullet bullettemplate;
    Enemy enemytemplate;

    std::list<PlayerBullet*> bullet_list;
    std::list<Enemy*> enemy_list;

    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
};
