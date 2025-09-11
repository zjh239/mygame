module;
#include <SDL3/SDL.h>
#include <typeinfo>

export module menu;
import scene;
import scenebus;

export class Menu: public Scene{
public:
    Menu(EventBus& bus) : m_bus(bus) {}

    void onExit() {
        SDL_Log("Scene A is ending, publishing StartGameEvent.");
        // The scene just tells the bus what happened
        m_bus.publish<StartGameEvent>();
    }

    void init(SDL_Renderer* renderer) override{
    };

    void update() override{
    };

    void render(SDL_Renderer* renderer) override{
    };

    void on_render(std::function<void()> callback){
        callback();
    };

    void clean() override{
    };

    void handleevent(SDL_Event* event) override {
        if(event->key.key == SDLK_J){
            SDL_Log("The key is pressed.");
            onExit();
        }
    };

private:
    EventBus& m_bus;
};
