module;

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <spdlog/spdlog.h>

#include <string>
#include <iostream>
#include <vector>
#include <filesystem>
#include <unordered_map>

export module resource_manager;

import core.io;

export class ResourceManager{
public:
    static ResourceManager& get_instance(){
        static ResourceManager* s_instance = new ResourceManager;
        return *s_instance;
    };

    auto get_surface(std::string filepath) -> SDL_Surface* {
        auto search{m_surface.find(filepath)};
        if(search != m_surface.end()){
            return search->second;
        }else{
            SDL_Surface* surface = IMG_Load(filepath.c_str());
            m_surface.insert(std::make_pair(filepath, surface));
            std::cout<<"Image loaded: "<<filepath.c_str()<<std::endl;
            return surface;
        }

        return nullptr;
    };

private:
    ResourceManager(){};

    ResourceManager(ResourceManager const&){};

    ResourceManager operator= (ResourceManager const& rhs){
        return *this;
    };

    std::unordered_map<std::string, SDL_Surface*> m_surface;
};

export {

SDL_Texture* load_texture(SDL_Renderer* renderer, std::string file){

    if (!file_exist(file)) spdlog::critical("Cannot find file at: {}", file);
    SDL_Texture* tex = IMG_LoadTexture(renderer, file.c_str());
    if (!tex) spdlog::critical("Failed to load: {}", file);
    return tex;
};

};
