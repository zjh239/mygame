#include "EventBus.h"
#include <SDL3/SDL.h>

class Menu : Scene {
public:
    // A scene needs a reference to the event bus
    Menu(EventBus& bus) : bus_(bus) {}

    void onExit() {
        std::cout << "Scene A is ending, publishing StartGameEvent." << std::endl;
        // The scene just tells the bus what happened
        bus_.publish<StartGameEvent>();
    }

    void handleevent(SDL_Event* event) override {
        if(event->key.key == SDLK_J){
            SDL_Log("The key is pressed.");
            onExit();
        }
    };

private:
    EventBus& bus_;
};
