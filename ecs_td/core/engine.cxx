module;

#include <iostream>
#include <vector>

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <spdlog/spdlog.h>

export module engine;

import animation;
import core.time;
import vars;

export {

using m_renderer = SDL_Renderer;

}

export class Engine{

public:
    Engine(){
        std::cout<<"Game engine constructed."<<std::endl;
    };
    ~Engine(){
        std::cout<<"Game engine deconstructed."<<std::endl;
    };

    void init(){
        // spdlog::set_level(spdlog::level::debug);
        // spdlog::debug("This message should be displayed..");

        SDL_Init(SDL_INIT_VIDEO);

        window_ = SDL_CreateWindow("Test Title", screen_w, screen_h, 0);

        if(!window_){
            SDL_Log("Failed to create window or renderer: %s", SDL_GetError());
            return;
        }

        int count = SDL_GetNumRenderDrivers();
        for (int i = 0; i < count; ++i) {
            const char* name = SDL_GetRenderDriver(i);
            spdlog::info("Render driver[{}]: {}", i, name);
        }

        // SDL_PropertiesID props = SDL_CreateProperties();
        // SDL_SetPointerProperty(props, SDL_PROP_RENDERER_CREATE_WINDOW_POINTER, window_);

        const char* drivers[] = {"software", "gpu", "vulkan"};
        for (auto driver : drivers) {
            // SDL_SetStringProperty(props, SDL_PROP_RENDERER_CREATE_NAME_STRING, driver);
            // renderer_ = SDL_CreateRendererWithProperties(props);
            renderer_ = SDL_CreateRenderer(window_, driver);
            if (renderer_) {
                spdlog::info("Renderer created with driver: {}", driver);
                break;
            }
        }

        SDL_SetRenderDrawColor(renderer_, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer_);
        SDL_RenderPresent(renderer_);

        // Setup Dear ImGui context
        float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

        // Setup Dear ImGui style
        // ImGui::StyleColorsDark();
        ImGui::StyleColorsLight();

        // Setup scaling
        ImGuiStyle& style = ImGui::GetStyle();
        style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
        style.FontScaleDpi = main_scale;        // Set initial font scale. (using io.ConfigDpiScaleFonts=true makes this unnecessary. We leave both here for documentation purpose)

        // Setup Platform/Renderer backends
        ImGui_ImplSDL3_InitForSDLRenderer(window_, renderer_);
        ImGui_ImplSDLRenderer3_Init(renderer_);
        // lastTime = SDL_GetPerformanceCounter();
        // frequency = SDL_GetPerformanceFrequency();

    };

    void update(){
        SDL_Event event;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                isrunning=false;
            }
        }

        SDL_SetRenderDrawColor(renderer_, 0,0,0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer_);

        // for(auto& tt: tex){
        //     tt.draw(50,50,500,300);
        //     tt.render(renderer_);
        // }

        SDL_RenderPresent(renderer_);
        // return true;
    };

    void quit(){
        std::cout<<"Game engine deconstructed in quiting."<<std::endl;
        SDL_DestroyRenderer(renderer_);
        SDL_DestroyWindow(window_);
        SDL_Quit();
    };

    SDL_Window* getwindow(){return window_;};
    SDL_Renderer* getrenderer(){return renderer_;};

    bool isrunning=true;

private:

    // Engine(const Engine&) = delete;
    // Engine& operator=(const Engine&)=delete;

    SDL_Window* window_;

    SDL_Renderer* renderer_;

};
