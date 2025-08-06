module;

#include <string>
#include <iostream>
#include <SDL3/SDL.h>

import resource_manager;

export module draw;

export class TextureRectangle{
public:
    TextureRectangle(SDL_Renderer*& renderer, std::string filepath){
        SDL_Surface* retrieveSurface = ResourceManager::get_instance().get_surface(filepath);

        // SDL_Surface* retrieveSurface = SDL_LoadBMP(filepath.c_str());

        m_texture = SDL_CreateTextureFromSurface(renderer, retrieveSurface);
    };

    ~TextureRectangle(){
        SDL_DestroyTexture(m_texture);
    };

    void set_properties(int x, int y, int w, int h){
        m_rectangle.x = x;
        m_rectangle.y = y;
        m_rectangle.w = w;
        m_rectangle.h = h;
    };

    void update(){

    };
    void render(SDL_Renderer*& renderer){
        SDL_RenderTexture(renderer, m_texture, NULL, &m_rectangle);
    };

private:
    SDL_FRect m_rectangle;
    SDL_Texture* m_texture;
};
