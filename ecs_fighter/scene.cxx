//
module;
#include <SDL3/SDL.h>

#include <memory>
#include <vector>
export module scene;

import object;

class Game;

export class Scene: public Object{
    int camera_x_ = 1;
    int camera_y_ = 1;

public:
    Scene(std::shared_ptr<Game> game_owner): Object(game_owner){};
    virtual ~Scene()=default;

    virtual void init() override {};
    virtual void update(float dt) override {};
    virtual void render() override {};
    virtual void clean() override {};
    virtual void handleevent() override {};

};
