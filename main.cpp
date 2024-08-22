// #include "/usr/include/SDL2/SDL.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <string>
// #include "/usr/include/SDL2/SDL_image.h"
// #include "/usr/include/SDL2/SDL_mixer.h"
// #include "/usr/include/SDL2/SDL_ttf.h"

class textureRect{
public:
    textureRect(SDL_Renderer*& renderer, std::string filepath){
        SDL_Surface* surface = SDL_LoadBMP(filepath.c_str());
        m_texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    ~textureRect(){
        SDL_DestroyTexture(m_texture);
    }
    void setRectProperties(int x, int y, int w, int h){
        m_rectangle.x = x;
        m_rectangle.y = y;
        m_rectangle.w = w;
        m_rectangle.h = h;
    }
    void Update(){

    }
    void Render(SDL_Renderer*& renderer){
        SDL_RenderCopy(renderer,m_texture,NULL,&m_rectangle);
    }
private:
    SDL_Rect m_rectangle;
    SDL_Texture* m_texture;
};

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

void SetPixel(SDL_Surface *surface, int x, int y, uint8_t r, uint8_t g, uint8_t b){
    SDL_LockSurface(surface);
    std::cout << "left mouse is clicked ("<<x<<", "<<y<<")\n";
    uint8_t* pixelArray = (uint8_t*)surface->pixels;
    pixelArray[y*surface->pitch +x*surface->format->BytesPerPixel+0] = r;
    pixelArray[y*surface->pitch +x*surface->format->BytesPerPixel+1] = g;
    pixelArray[y*surface->pitch +x*surface->format->BytesPerPixel+2] = b;
    SDL_UnlockSurface(surface);
}

int main(int argc, char *argv[]){

    SDL_Window *window = NULL;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Test Title",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = NULL;
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (window == NULL){
        printf("Cannot open window: %s\n", SDL_GetError());
    };

    textureRect rect(renderer, "logo.bmp");

    bool gameIsRunning = true;
    while(gameIsRunning){
        SDL_Event event;

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_QUIT){
                gameIsRunning=false;
            }
        }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 5, 5, 100, 120);
        SDL_RenderClear(renderer);

        rect.setRectProperties(50,50,150,150);
        rect.Render(renderer);

        SDL_RenderPresent(renderer);
    }

    // SDL_DestroyTexture(texture);

    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
