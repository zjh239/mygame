module;

import <string>;
import <iostream>;
import <SDL2/SDL.h>;
import <unordered_map>;

module resourceManager;

resMgr::resMgr(){

}

resMgr::resMgr(resMgr const&){

}

resMgr resMgr::operator = (resMgr const& rhs){
    return *this;
}

resMgr& resMgr::getInstance(){
    static resMgr* s_instance = new resMgr;
    return *s_instance;
}

SDL_Surface* resMgr::getSurface(std::string filepath){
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
}
