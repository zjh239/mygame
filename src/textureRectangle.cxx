module;

#include <string>
#include <iostream>
#include <SDL3/SDL.h>

import resourceManager;

export module draw;

export class textureRect{
public:
    textureRect(SDL_Renderer*& renderer, std::string filepath){
        SDL_Surface* retrieveSurface = resMgr::getInstance().getSurface("../resources/logo.bmp");

        // SDL_Surface* retrieveSurface = SDL_LoadBMP(filepath.c_str());

        m_texture = SDL_CreateTextureFromSurface(renderer, retrieveSurface);
    };

    ~textureRect(){
        SDL_DestroyTexture(m_texture);
    };

    void setRectProperties(int x, int y, int w, int h){
        m_rectangle.x = x;
        m_rectangle.y = y;
        m_rectangle.w = w;
        m_rectangle.h = h;
    };

    void Update(){

    };
    void Render(SDL_Renderer*& renderer){
        SDL_RenderTexture(renderer,m_texture,NULL,&m_rectangle);
    };

private:
    SDL_FRect m_rectangle;
    SDL_Texture* m_texture;
};
