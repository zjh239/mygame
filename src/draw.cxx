export module draw;

import <string>;
import <SDL2/SDL.h>;

export class textureRect{
public:
    textureRect(SDL_Renderer*& renderer, std::string filepath);
    ~textureRect();
    void setRectProperties(int x, int y, int w, int h);
    void Update();
    void Render(SDL_Renderer*& renderer);

private:
    SDL_Rect m_rectangle;
    SDL_Texture* m_texture;
};
