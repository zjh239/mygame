//
module;
#include <memory>

#include <SDL3/SDL.h>

export module scene.map;

import camera;
import vars;

export class Map{

//the tile size is 120*60.
float half_h = 30.0f;   // half of the mesh height. More handy to half it.
float half_w = 2*half_h;

float mesh_h = 2*half_h;
float mesh_w = 2*mesh_h;

int grid_num = 20;
float grid_h = mesh_h*grid_num;
float grid_w = mesh_w*grid_num;

vec2 origin = vec2(0.0f, -0.5*grid_h);

std::shared_ptr<vec2> bottom;

public:
void draw_grid(SDL_Renderer* renderer, const Camera* camera){
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, SDL_ALPHA_OPAQUE);

    auto cam_pos = vec2(camera->x, camera->y);

    for (int i= 0; i<=grid_num; ++i){
        // calculate points of each line, convert to screen position.
        vec2 p1 = vec2(half_w*i, -0.5*grid_h+half_h*i) - cam_pos;
        vec2 p2 = vec2(-0.5*grid_w+half_w*i, half_h*i)- cam_pos;
        vec2 p3 = vec2(-half_w*i, -0.5*grid_h+half_h*i)- cam_pos;
        vec2 p4 = vec2(0.5*grid_w-half_w*i, half_h*i)- cam_pos;

        SDL_RenderLine(renderer, camera->zoom*p1.x, camera->zoom*p1.y,
                       camera->zoom*p2.x, camera->zoom*p2.y);
        SDL_RenderLine(renderer, camera->zoom*p3.x, camera->zoom*p3.y,
                       camera->zoom*p4.x, camera->zoom*p4.y);
    }
};

/*
The mesh in our code is defined as
     /     \
   /  \1,1/  \
  /2,1 \ / 1,2\
  \    / \    /
   \  /2,2\  /
     \     /
*/

// get the mesh the mouse is in.
vec2i get_mesh(const float x, const float y, const Camera* camera){

    float fx=x/camera->zoom + camera->x - origin.x;
    float fy=y/camera->zoom + camera->y - origin.y;

    float ix = ( fx + fy*2.0f ) / 120.0f;
    float iy = (-fx + fy*2.0f ) / 120.0f;

    return vec2i(ix, iy);
};

// get the mesh the mouse is in.
vec2 get_screen_xy(const float mx, const float my, const Camera* camera){

    vec2i id = get_mesh(mx, my, camera);

    float x = (id.x-id.y)*half_w;
    float y = (id.x+id.y)*half_h;
    // convert to map coord.
    vec2 a=vec2(x, y) + origin;

    return a;
};

// if the mouse is inside the map.
bool is_on_map(const float x, const float y){
    return false;
};

// get the mesh vertices of a mesh, i.e., map coord.
void get_mesh_vertex(const float mx, const float my, const Camera* camera){

    vec2i id = get_mesh(mx, my, camera);

    float x = (id.x-id.y)*half_w;
    float y = (id.x+id.y)*half_h;
    // convert to screen
    vec2 a=(vec2(x - camera->x, y - camera->y) + origin)*camera->zoom;
    bottom = std::make_shared<vec2>(a);

    return;
};


void render_diamond(SDL_Renderer* renderer, const float zoom)
{
    if (!bottom) return;   // quit if bottom point does not exist.

    SDL_FColor color = {1.0f, 1.0f, 0.0f, 1.0f};
    SDL_Vertex vertices[4] = {
        { {bottom->x,  bottom->y}, color, {0, 0} },  // bottom
        { {bottom->x + half_w*zoom, bottom->y+half_h*zoom  }, color, {0, 0} },  // right
        { {bottom->x,  bottom->y+mesh_h*zoom}, color, {0, 0} },  // top
        { {bottom->x - half_w*zoom, bottom->y+half_h*zoom  }, color, {0, 0} },  // left
    };

    // Two triangles: top-right-bottom, top-bottom-left
    int indices[] = {
        0, 1, 2,   // top, right, bottom
        0, 2, 3    // top, bottom, left
    };

    SDL_RenderGeometry(renderer, NULL, vertices, 4, indices, 6);
};

};
