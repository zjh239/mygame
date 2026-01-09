//
module;
#include <SDL3/SDL.h>

#include <filesystem>
#include <string>
export module core.io;

export {
std::string get_base_path(){

    const char* exe_path = SDL_GetBasePath();
    std::string base = exe_path;
    return base;

};

bool file_exist(std::string path){
    return std::filesystem::exists(path);
};

std::string get_current_path(){
    return std::filesystem::current_path();
};

void get_current_path(std::string path){
    std::filesystem::current_path(path);
};
//
// void load_static(){};

}
