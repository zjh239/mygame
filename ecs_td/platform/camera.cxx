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

    void camera_update(){
        auto keystate = SDL_GetKeyboardState(NULL);
        if(keystate[SDL_SCANCODE_UP]){
            //move camera pos.
            this->y -= 5;
        }
        if(keystate[SDL_SCANCODE_DOWN]){
            this->y += 5;
        }
        if(keystate[SDL_SCANCODE_LEFT]){
            this->x -= 5;
        }
        if(keystate[SDL_SCANCODE_RIGHT]){
            this->x += 5;
        }
        if(keystate[SDL_SCANCODE_MINUS]){
            zoom -= 0.04f;
        }
        if(keystate[SDL_SCANCODE_EQUALS]){
            zoom += 0.04f;
        }
    };
};
