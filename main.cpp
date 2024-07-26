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

    screen = SDL_GetWindowSurface(window);

    SDL_Surface *image;

    image = SDL_LoadBMP("logo.bmp");

    SDL_BlitSurface(image, NULL, screen, NULL);
    SDL_FreeSurface(image);
    SDL_UpdateWindowSurface(window);

    if (window == NULL){
        printf("Cannot open window: %s\n", SDL_GetError());
    };

    // SDL_Delay(3000);
    bool gameIsRunning = true;
    while(gameIsRunning){
        SDL_Event event;

        int x,y;
        Uint32 buttons;
        buttons = SDL_GetMouseState(&x,&y);

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_QUIT){
                gameIsRunning=false;
            }
            if(event.button.button == SDL_BUTTON_LEFT){
                SetPixel(screen, x, y, 0, 0, 0);
            }
            if(event.button.button == SDL_BUTTON_RIGHT){
                SetPixel(screen, x, y, 255, 128, 128);
            }
            if(event.type == SDL_MOUSEMOTION){
                std::cout << "mouse is moving\n";
            }
            if(event.type == SDL_KEYDOWN){
                std::cout << "you pressed a key\n";
                if(event.key.keysym.sym == SDLK_0){
                    std::cout << "0 was pressed\n";
                }else{
                    std::cout << "0 was not pressed\n";
                }
            }

            const Uint8* state = SDL_GetKeyboardState(NULL);
            if(state[SDL_SCANCODE_RIGHT]){
                std::cout << "right arrow key is pressed\n";
            }
            SDL_UpdateWindowSurface(window);
        }
    }


    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
