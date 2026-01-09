//
module;

#include <SDL3/SDL.h>

export module scene.map;

import camera;
import vars;

export class Map{

public:
void draw_grid(SDL_Renderer* renderer, Camera* camera){
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, SDL_ALPHA_OPAQUE);
    //the tile size is 120*60.
    int grid_num = 500;
    float line_len = 60.0f*grid_num;
    for (int i= -1*grid_num; i<=grid_num; ++i){
        vec2 p1 = vec2(line_len+60*i - camera->x, 0.0f+30*i - camera->y);
        vec2 p2 = vec2(-1*line_len + 60*i - camera->x, line_len*0.5f + 30*i - camera->y);
        vec2 p3 = vec2(-line_len-60*i - camera->x, 0.0f+30*i - camera->y);
        vec2 p4 = vec2(line_len - 60*i - camera->x, line_len*0.5f + 30*i - camera->y);

        SDL_RenderLine(renderer, p1.x, p1.y, p2.x, p2.y);
        SDL_RenderLine(renderer, p3.x, p3.y, p4.x, p4.y);
    }
};
};
