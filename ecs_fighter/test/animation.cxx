// animation.cxx
module;

#include <string>
#include <SDL3/SDL.h>

import resource_manager;

export module animation;

export class Animation{
public:
    Animation(SDL_Renderer*& renderer, std::string filepath){
        SDL_Surface* retrieve_surface = ResourceManager::get_instance().get_surface(filepath);
        m_texture = SDL_CreateTextureFromSurface(renderer, retrieve_surface);
    };

    ~Animation(){
        SDL_DestroyTexture(m_texture);
    };

    void draw(int x, int y, int w, int h){
        m_rect.x = x;
        m_rect.y = y;
        m_rect.w = w;
        m_rect.h = h;
    };

    void play_frame(int x, int y, int w, int h, int frame){
        m_src.x = x+w*frame;
        m_src.y = y;
        m_src.w = w;
        m_src.h = h;
    };

    void update(){

    };

    void render(SDL_Renderer*& renderer){
        SDL_RenderTexture(renderer, m_texture, NULL, &m_rect);
    };

private:
    SDL_Rect m_src;
    SDL_FRect m_rect;
    SDL_Texture* m_texture;
};
