module;

#include <string>
#include <iostream>
#include <SDL3/SDL.h>
#include <unordered_map>

export module resourceManager;

export class resMgr{
public:
    static resMgr& getInstance(){
        static resMgr* s_instance = new resMgr;
        return *s_instance;
    };

    SDL_Surface* getSurface(std::string filepath){
        auto search{m_surface.find(filepath)};
        if(search != m_surface.end()){
            return search->second;
            // return m_surface[filepath];
        }else{
            SDL_Surface* surface = SDL_LoadBMP(filepath.c_str());
            m_surface.insert(std::make_pair(filepath, surface));
            std::cout<<"Image loaded: "<<filepath.c_str()<<std::endl;
            return surface;
            // return m_surface[filepath];
        }

        return nullptr;
    };

private:
    resMgr(){

    };

    resMgr(resMgr const&){

    };

    resMgr operator = (resMgr const& rhs){
        return *this;
    };

    std::unordered_map<std::string, SDL_Surface*> m_surface;
};
