// g++ -std=c++20 -fmodules-ts -x c++-header -fdirectives-only /usr/include/SDL2/SDL.h -DSDL_cpuinfo_h_
// g++ -std=c++20 -fmodules-ts -x c++-system-header iostream
// g++ -std=c++20 -fmodules-ts cpp20.cpp -lSDL2

import game;

const int SCREEN_WIDTH = 1200;
const int SCREEN_HEIGHT = 900;

int main(int argc, char *argv[]){

    Game game;

    game.init();

    while(game.update());

    game.quit();


    // std::cout<<"Change something"<<std::endl;
    //
    // SDL_Window *window = NULL;
    //
    // SDL_Init(SDL_INIT_VIDEO);
    //
    // window = SDL_CreateWindow(
    //     "Test Title",
    //     SCREEN_WIDTH,
    //     SCREEN_HEIGHT,
    //     SDL_WINDOW_VULKAN
    // );
    //
    // int count = SDL_GetNumRenderDrivers();
    // for (int i = 0; i < count; ++i) {
    //     const char* name = SDL_GetRenderDriver(i);
    //     SDL_Log("Render driver[%d]: %s", i, name);
    // }
    //
    // SDL_Renderer* renderer = nullptr;
    // renderer = SDL_CreateRenderer(window, NULL);//"gpu");
    //
    // if (window == NULL){
    //     printf("Cannot open window: %s\n", SDL_GetError());
    // };
    // TextureRectangle rec(renderer, "../resources/academy/academy_00001.png");
    // TextureRectangle rec2(renderer, "../resources/academy/academy_00002.png");
    //
    // Performance bench;
    //
    // int run = 1;
    // while (run){
    // SDL_Event event;
    //
    //     while(SDL_PollEvent(&event)){
    //
    //         if(event.type == SDL_EVENT_QUIT){
    //             run = 0;
    //         }
    //
    //     }
    //
    //     SDL_SetRenderDrawColor(renderer, 0,0,0, SDL_ALPHA_OPAQUE);
    //     SDL_RenderClear(renderer);
    //
    //     rec.set_properties(50,50,500,300);
    //     rec.render(renderer);
    //     rec2.set_properties(600, 100, 400, 400);
    //     rec2.render(renderer);
    //
    //     SDL_RenderPresent(renderer);
    //
    //     bench.IncreaseFrameCount();
    //     bench.PrintEverySecond();
    // }
    //
    // SDL_DestroyWindow(window);
    //
    // SDL_Quit();

    return 0;
}
