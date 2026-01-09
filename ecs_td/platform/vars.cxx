export module vars;

export{
const int screen_w=2400;
const int screen_h=1350;

struct vec2 {
    float x = 0.0f;
    float y = 0.0f;

    vec2(){}
    vec2(float _x, float _y): x(_x), y(_y) {}

    inline vec2 operator-(vec2 rhs) const { return {x - rhs.x, y - rhs.y}; }
    // inline vec2 operator-(const std::initializer_list<int> &rhs) const { assert(rhs.size() > 0);
    //     return rhs.size() > 1 ? vec2{x - *rhs.begin(), y - *(rhs.begin() + 1)} : vec2{x - *rhs.begin(), y - *rhs.begin()};
    // }
    inline vec2 operator-=(vec2 rhs) { *this = *this - rhs; return *this; }
    inline vec2 operator/(float v) const { return vec2(this->x / v, this->y / v); }
    inline vec2 operator+(vec2 rhs) const { return {x + rhs.x, y + rhs.y}; }
    inline vec2 operator+=(vec2 rhs) { *this = *this + rhs; return *this; }
    inline vec2 operator*(float v) const { return vec2(this->x * v, this->y * v); }
    inline vec2 operator*=(float v) { *this = vec2(this->x * v, this->y * v); return *this; }
    inline bool operator==(vec2 rhs) const { return (x == rhs.x && y == rhs.y); }
    inline bool operator!=(vec2 rhs) const { return !(*this == rhs); }
};

struct vec2i {
    int x = 0;
    int y = 0;

    vec2i() {}

    vec2i(int _x, int _y) : x(_x), y(_y) {}

    inline vec2i operator-(vec2i rhs) const { return {x - rhs.x, y - rhs.y}; }
    // inline vec2i operator-(const std::initializer_list<int> &rhs) const { assert(rhs.size() > 0);
    //     return rhs.size() > 1 ? vec2i{x - *rhs.begin(), y - *(rhs.begin() + 1)} : vec2i{x - *rhs.begin(), y - *rhs.begin()};
    // }
    inline vec2i operator-=(vec2i rhs) { *this = *this - rhs; return *this; }
    inline vec2i operator/(float v) const { return vec2i(this->x / v, this->y / v); }
    inline vec2i operator+(vec2i rhs) const { return {x + rhs.x, y + rhs.y}; }
    inline vec2i operator+=(vec2i rhs) { *this = *this + rhs; return *this; }
    inline vec2i operator*(float v) const { return vec2i(this->x * v, this->y * v); }
    inline vec2i operator*=(float v) { *this = vec2i(this->x * v, this->y * v); return *this; }
    inline bool operator==(vec2i rhs) const { return (x == rhs.x && y == rhs.y); }
    inline bool operator!=(vec2i rhs) const { return !(*this == rhs); }
};

struct rect {
    vec2 tl;
    vec2 br;

    // Constructor
    rect(const vec2& topL, const vec2& bottomR) : tl(topL), br(bottomR) {}

    inline float width() const { return br.x - tl.x; }
    inline float height() const { return br.y - tl.y; }
    inline bool inside(const vec2& point) const { return (point.x >= tl.x && point.x <= br.x && point.y >= tl.y && point.y <= br.y); }
    inline bool valid() const { return height() > 0 && width() > 0; }
};

}

