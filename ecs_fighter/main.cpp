// g++ -std=c++20 -fmodules-ts -x c++-header -fdirectives-only /usr/include/SDL2/SDL.h -DSDL_cpuinfo_h_
// g++ -std=c++20 -fmodules-ts -x c++-system-header iostream
// g++ -std=c++20 -fmodules-ts cpp20.cpp -lSDL2
#include <SDL3/SDL.h>

int main(int argc, char *argv[]){

    Engine::init();

    //init scene
    EventBus bus;
    Menu m_menu(bus);
    City m_city(bus);

    Scene* m_scene = Menu*;
    m_sene->init();

    bool m_isrunning = 1;

    while(m_isrunning){
        float lastTime = SDL_GetTicks();

        SDL_Event event;

        while(SDL_PollEvent(event)){
            if(event->type == SDL_EVENT_QUIT){
                m_isrunning=false;
                return;
            }

            m_scene->handleevent(event);
        }

        m_scene->update();

        SDL_RenderClear(main_renderer);

        m_scene->render(main_renderer);

        SDL_RenderPresent(main_renderer);

        float currentTime = SDL_GetTicks();
        float deltaTime = currentTime - lastTime;

        if (deltaTime < FIXED_TIMESTEP){
            SDL_Delay(FIXED_TIMESTEP - deltaTime);
            deltaTime = deltaTime / 1000.0f;
        }else{
            deltaTime = 1000.0f;
        }

    };

    return 0;
}
#include "EventBus.h"
#include "GameManager.h"
#include "SceneA.h" // The main menu scene

int main() {
    EventBus bus;
    GameManager gameManager(bus);

    // Create the initial scene (e.g., the Main Menu)
    SceneA mainMenu(bus);

    // The main game loop would run here...
    // For demonstration, we'll just call the transition logic
    mainMenu.onExit("Player1");

    // The GameManager's onStartGame method is automatically called by the event bus
    // at this point, replacing the active scene with a new one.

    return 0;
}

