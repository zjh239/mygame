module;

import <string>;
import <iostream>;
import <SDL2/SDL.h>;

import resourceManager;

module draw;

textureRect::textureRect(SDL_Renderer*& renderer, std::string filepath){
    SDL_Surface* retrieveSurface = resMgr::getInstance().getSurface("logo.bmp");

    // SDL_Surface* retrieveSurface = SDL_LoadBMP(filepath.c_str());

    m_texture = SDL_CreateTextureFromSurface(renderer, retrieveSurface);

}
textureRect::~textureRect(){
    SDL_DestroyTexture(m_texture);
}
void textureRect::setRectProperties(int x, int y, int w, int h){
    m_rectangle.x = x;
    m_rectangle.y = y;
    m_rectangle.w = w;
    m_rectangle.h = h;
}
void textureRect::Update(){

}
void textureRect::Render(SDL_Renderer*& renderer){
    SDL_RenderCopy(renderer,m_texture,NULL,&m_rectangle);
}

