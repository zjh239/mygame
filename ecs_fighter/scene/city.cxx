#include "EventBus.h"

class SceneB {
public:
    // Scene B takes a reference to the event bus
    SceneB(EventBus& bus) : bus_(bus) {
        // Scene B registers its callback function with the bus.
        // It tells the bus to call `initialize()` when a StartGameEvent is published.
        bus_.subscribe<StartGameEvent>([this]() {
            this->initialize();
        });
    }

    void initialize() {
        std::cout << "Scene B received the event and is now initializing." << std::endl;
        // Initialization logic for the new scene goes here
    }

private:
    EventBus& bus_;
};
