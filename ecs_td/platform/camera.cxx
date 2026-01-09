// camera.cxx
module;
#include <SDL3/SDL.h>

export module camera;

export class Camera{

public:
    float zoom;
    float x, y;
    float w, h;

    Camera(){};
    ~Camera(){};

    float map_to_cam(float map_xy){
        float cam_xy;
        cam_xy = zoom*(map_xy - x);


        return cam_xy;
    };
};
