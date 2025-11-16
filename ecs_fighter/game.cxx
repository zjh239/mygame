//
module;
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <spdlog/spdlog.h>

#include <memory>
#include <string>
export module game;

import object;
// import main_scene;

export class Game : public std::enable_shared_from_this<Game> {
    Game(){}

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    SDL_Window* window_;
    SDL_Renderer* renderer_;

    bool is_running_ = true;

public:
    static Game& GetInstance(){
        static Game instance;
        return instance;
    };

    void run(){
        while(is_running_){
            // lastTime = SDL_GetTicks();
            // SDL_Event event;
            handleEvent();
            update(0.0f);
            render();

            // currentTime = SDL_GetTicks();
            // float deltaTime = currentTime - lastTime;
            //
            // if (deltaTime < FIXED_TIMESTEP){
            //     SDL_Delay(FIXED_TIMESTEP - deltaTime);
            //     deltaTime = deltaTime / 1000.0f;
            // }else{
            //     deltaTime = 1000.0f;
            // }

        };

    };

    void init(){
        SDL_Init(SDL_INIT_VIDEO);
        int count = SDL_GetNumRenderDrivers();
        for (int i = 0; i < count; ++i) {
            const char* name = SDL_GetRenderDriver(i);
            SDL_Log("Render driver[%d]: %s", i, name);
        }
        int screen_w = 800;
        int screen_h = 600;
        SDL_CreateWindowAndRenderer("Test Title", screen_w, screen_h, SDL_WINDOW_RESIZABLE, &window_, &renderer_);
        if (!window_ || !renderer_) {
            SDL_Log("Failed to create window or renderer: %s", SDL_GetError());
            return;
        }

        SDL_SetRenderLogicalPresentation(renderer_, screen_w, screen_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);

        SDL_RenderClear(renderer_);
        SDL_RenderPresent(renderer_);
    };

    void handleEvent(){
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_EVENT_QUIT:
                    is_running_=false;
                    spdlog::info("Quiting signal detected.");
                    break;
                default:
                    break;
            }
        }
    };

    void update(float dt){

    };

    void render(){

    };

    void clean(){
        spdlog::info("Game engine deconstructed in quiting.");
        SDL_DestroyRenderer(renderer_);
        SDL_DestroyWindow(window_);
        SDL_Quit();
    };

};
