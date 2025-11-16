// g++ -std=c++20 -fmodules-ts -x c++-header -fdirectives-only /usr/include/SDL2/SDL.h -DSDL_cpuinfo_h_
// g++ -std=c++20 -fmodules-ts -x c++-system-header iostream
// g++ -std=c++20 -fmodules-ts cpp20.cpp -lSDL2

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <spdlog/spdlog.h>
// #include <imgui.h>
// #include <imgui_impl_sdl3.h>
// #include <imgui_impl_sdlrenderer3.h>

import game;
// import animation;
// import engine;

// void ImGuiInit(){
//
// }
//
// void ImGuiLoop(){
//
// }
//
// void ImGuiShutdown(){
//
// }

int main(int argc, char *argv[]){

    // SDL_Init(SDL_INIT_VIDEO);

    // if(SDL_Init(SDL_INIT_VIDEO) != 0){
        // SDL_Log("Failed to init: %s", SDL_GetError());
        // return;
    // }

    // int count = SDL_GetNumRenderDrivers();
    // for (int i = 0; i < count; ++i) {
    //     const char* name = SDL_GetRenderDriver(i);
    //     SDL_Log("Render driver[%d]: %s", i, name);
    // }
    //
    // main_window = SDL_CreateWindow("Test Title", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE);
    // if (!main_window) {
    //     SDL_Log("Failed to create window: %s", SDL_GetError());
    //     return;
    // }
    //
    // main_renderer = SDL_CreateRenderer(main_window, nullptr);
    // if (!main_renderer) {
    //     SDL_Log("Failed to create renderer: %s", SDL_GetError());
    //     return;
    // }
    //
    // SDL_SetRenderDrawColor(main_renderer, 0,0,0, SDL_ALPHA_OPAQUE);
    // SDL_RenderClear(main_renderer);
    // SDL_RenderPresent(main_renderer);

    auto& game = Game::GetInstance();
    game.init();
    game.run();


    return 0;
}

