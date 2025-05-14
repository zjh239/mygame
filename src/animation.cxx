module;

#include <string>
#include <SDL3/SDL.h>

import resourceManager;

export module animation;

export class animation{
public:
    animation(SDL_Renderer*& renderer, std::string filepath){
        SDL_Surface* retrieveSurface = resMgr::getInstance().getSurface(filepath);
        m_texture = SDL_CreateTextureFromSurface(renderer, retrieveSurface);
    };

    ~animation(){
        SDL_DestroyTexture(m_texture);
    };

    void draw(int x, int y, int w, int h){
        m_rect.x = x;
        m_rect.y = y;
        m_rect.w = w;
        m_rect.h = h;
    };

    void playFrame(int x, int y, int w, int h, int frame){
        m_src.x = x+w*frame;
        m_src.y = y;
        m_src.w = w;
        m_src.h = h;
    };

    void update();

    void render(SDL_Renderer*& renderer);

private:
    SDL_Rect m_src;
    SDL_Rect m_rect;
    SDL_Texture* m_texture;
};
