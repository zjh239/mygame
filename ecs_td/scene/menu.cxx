module;
#include <list>
#include <random>
#include <typeinfo>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>


export module scene.menu;

import scene.scene;
import vars;
import core.scenebus;

export class Menu: public Scene{

bool change_scene = false; // scene change flag
TTF_Font* font = nullptr;
SDL_Surface* surface = nullptr;
SDL_Texture* text_tex = nullptr;
SDL_FRect text_rects;

public:
// Menu()=default;
// Menu() {};
using Scene::Scene;

virtual ~Menu()=default;

void init(SDL_Renderer* renderer) override{
    if (TTF_Init() < 0) {
        spdlog::critical("TTF_Init failed: {}", SDL_GetError());
        SDL_Quit();
        return;
    }

    const char* font_path = "../resources/FandolHei-Bold.otf";

    font = TTF_OpenFont(font_path, 48);

    std::string texts = "按下P进入游戏\n \n方向键 - 移动镜头\n'=,-'移近、拉远镜头";
    size_t length = sizeof(texts);

    SDL_Color color = {255, 255, 0, 255};
    surface = TTF_RenderText_Blended(font, texts.c_str(), length, color);

    text_rects = {screen_w/2.0f - surface->w/2.0f, screen_h/2.0f - surface->h/2.0f,
                  surface->w, surface->h};
    text_tex = SDL_CreateTextureFromSurface(renderer, surface);
};

void update() override{
    keyinput();
    if (change_scene){
        spdlog::critical("Starting scene change.");
        clean();
        bus.emitSignal(SceneID::City);
    }
};

void render(SDL_Renderer* renderer) override{
    SDL_RenderTexture(renderer, text_tex, nullptr, &text_rects);
};

void clean() override{

    if (font){
        TTF_CloseFont(font);
        font = nullptr;
    }
};

void handleevent(SDL_Event* event) override {
    if (event->type == SDL_EVENT_KEY_DOWN &&
        event->key.scancode == SDL_SCANCODE_P &&
        !event->key.repeat)          // ignore OS key-repeat events
    {
        change_scene = true;
    }
};

void keyinput(){
    // auto keystate = SDL_GetKeyboardState(NULL);
    // if(keystate[SDL_SCANCODE_P]){
    //     change_scene = true;
    // }
};
};
