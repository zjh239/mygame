#include "EventBus.h"
#include <memory> // For std::unique_ptr

class Scene; // Forward declaration

class GameManager {
public:
    GameManager(EventBus& bus) : bus_(bus) {
        // Subscribe to the event that signals a scene change
        bus_.subscribe<StartGameEvent>([this](const StartGameEvent& event) {
            this->onStartGame();
        });
    }

    void onStartGame(const std::string& playerName) {
        std::cout << "GameManager received StartGameEvent. Changing scene..." << std::endl;
        // Destroy the current scene and create a new one
        activeScene_ = std::make_unique<GameplayScene>(bus_); // Assuming GameplayScene exists
        // You might also pass the playerName to the new scene
        activeScene_->initialize(playerName);
    }

private:
    EventBus& bus_;
    std::unique_ptr<Scene> activeScene_; // Pointer to the current scene
};
