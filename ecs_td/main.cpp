// g++ -std=c++20 -fmodules-ts -x c++-header -fdirectives-only /usr/include/SDL2/SDL.h -DSDL_cpuinfo_h_
// g++ -std=c++20 -fmodules-ts -x c++-system-header iostream
// g++ -std=c++20 -fmodules-ts cpp20.cpp -lSDL2

#include "game.hpp"

import animation;
import engine;

int main(int argc, char *argv[]){

    // Engine engine;
    // engine.init();
    // // while(engine.update());
    // while(engine.isrunning){
    //     engine.update();
    // }
    // engine.quit();

    Game game;
    game.init();
    game.run();

    return 0;
}


