//time.cxx
module;
#include <SDL3/SDL.h>
export module core.time;

export {
using time_ms = int;

inline time_ms& get_current_time() {
    static time_ms current_time = 0;  // ✅ 静态局部变量，全局唯一
    return current_time;
}

// access current time
inline time_ms current_time() {
    return get_current_time();
}

// update time.
inline void update_time() {
    get_current_time() = SDL_GetTicks();
}

};
