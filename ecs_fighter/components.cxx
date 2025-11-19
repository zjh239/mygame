//
module;
#include <string>

export module components;

export {

struct Position{
    float x,y;
};

struct Velocity{
    float dx,dy;
};

struct Size{
    int w,h;
};

struct Texture{
    std::string file;
};

}
