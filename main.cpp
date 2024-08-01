// #include "/usr/include/SDL2/SDL.h"
#include <SDL2/SDL.h>
#include <iostream>
// #include "/usr/include/SDL2/SDL_image.h"
// #include "/usr/include/SDL2/SDL_mixer.h"
// #include "/usr/include/SDL2/SDL_ttf.h"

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

    SDL_Surface *screen;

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

    SDL_Surface * surface = SDL_LoadBMP("logo.bmp");
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_FreeSurface(surface);

    // SDL_Delay(3000);
    SDL_Rect rectangle;
    rectangle.x = 50;
    rectangle.y = 50;
    rectangle.w = 250;
    rectangle.h = 150;

    SDL_Rect rectangle2;
    rectangle2.x = 50;
    rectangle2.y = 50;
    rectangle2.w = 250;
    rectangle2.h = 150;


    bool gameIsRunning = true;
    while(gameIsRunning){
        SDL_Event event;

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_QUIT){
                gameIsRunning=false;
            }
            if(event.type == SDL_MOUSEMOTION){
                rectangle2.x = event.motion.x;
                rectangle2.y = event.motion.y;
            }
        }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 5, 5, 100, 120);

        // SDL_RenderDrawRect(renderer, &rectangle);
        SDL_RenderCopy(renderer, texture, NULL, &rectangle);
        SDL_RenderCopy(renderer, texture, NULL, &rectangle2);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);

    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
