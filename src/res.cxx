export module resourceManager;

import <string>;

import <SDL2/SDL.h>;
import <unordered_map>;

export class resMgr{
public:
    static resMgr& getInstance();
    SDL_Surface* getSurface(std::string filepath);

private:
    resMgr();
    resMgr(resMgr const&);
    resMgr operator=(resMgr const&);

    std::unordered_map<std::string, SDL_Surface*> m_surface;
};
