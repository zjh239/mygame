module;
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

export module city;
import scene;
import object;
import engine;

export class City: public Scene{
public:
    City()=default;
    virtual ~City()=default;

    void init(SDL_Renderer* renderer) override{
        player.texture = IMG_LoadTexture(renderer, "../resources/fire/fire_00001.png");
        if(player.texture == nullptr){
            SDL_Log("Failed to create texture: %s", SDL_GetError());
        }
        // SDL_QueryTexture(player.texture, NULL, NULL, &player.w, &player.h);
        player.w=200;
        player.h=200;
        player.pos.x=300.0;
        player.pos.y=300.0;

    };
    void update() override{

    };

    void render(SDL_Renderer* renderer) override{

        SDL_FRect playerRect={player.pos.x, player.pos.y, static_cast<float>(player.w), static_cast<float>(player.h)};
        SDL_RenderTexture(renderer, player.texture, NULL, &playerRect);
    };

    void clean() override{

    };
    void handleevent(SDL_Event* event) override {

    };
private:
    Player player;
};
