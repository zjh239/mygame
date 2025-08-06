module;

#include <iostream>
#include <SDL3/SDL.h>

export module eventManager;

import animation;

export class Event{
public:
    Event(){default};
    ~Event(){default};

    std::vector<Animation> events;

private:
    smartptr
}
