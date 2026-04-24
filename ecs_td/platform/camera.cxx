// camera.cxx
// why camera file is in this folder?
module;
#include <SDL3/SDL.h>

export module camera;

export class Camera{

public:
    float zoom;
    float x, y;
    float w, h;

    Camera(){
        x = 0.0f;
        y = 0.0f;
        w = 0.0f;
        h = 0.0f;
        zoom = 1.0f;
    };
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
            y -= 5/zoom;
        }
        if(keystate[SDL_SCANCODE_DOWN]){
            y += 5/zoom;
        }
        if(keystate[SDL_SCANCODE_LEFT]){
            x -= 5/zoom;
        }
        if(keystate[SDL_SCANCODE_RIGHT]){
            x += 5/zoom;
        }
        if(keystate[SDL_SCANCODE_MINUS]){
            zoom -= 0.04f;
        }
        if(keystate[SDL_SCANCODE_EQUALS]){
            zoom += 0.04f;
        }
    };
};
