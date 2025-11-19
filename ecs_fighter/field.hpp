#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <entt/entt.hpp>
#include <random>
import scene;

class Field : public Scene{

    entt::registry reg;
    entt::dispatcher bus;

    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
public:
    Field(){};
    ~Field(){};

    void init(SDL_Renderer* renderer) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;
    void clean() override;
    void handleevent(SDL_Event* event) override;
    void keyinput();
    void spawnenemy();
};
