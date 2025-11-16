module;
#include <SDL3/SDL.h>
#include <memory>
export module object;

class Game;

export class Object{
protected:
    std::weak_ptr<Game> game_weak_ptr_;
public:
    Object(std::shared_ptr<Game> game_owner): game_weak_ptr_(game_owner){};
    virtual ~Object()=default;

    std::shared_ptr<Game> get_game() const {
        return game_weak_ptr_.lock();
    }

    virtual void init(){};
    virtual void update(float dt){};
    virtual void render(){};
    virtual void clean(){};
    virtual void handleevent(){};

};
