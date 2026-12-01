#pragma once
#include "SDL_render.h"
#include "SDL_video.h"
#include "box2d/math_types.h"
#include <ostream>

struct vec{
    int x,y;
    void set(b2Vec2 b2);
    explicit operator b2Vec2();
};
template<typename T1, typename T2> class duo{
    T1 a;
    T2 b;
};
std::ostream& operator<<(std::ostream& os, const vec& v);
void ppRun();
void ppQuit();
SDL_Window* ppGetWindow();
SDL_Renderer* ppGetRenderer();
vec ppGetD();
vec ppGetCo();
const char* ppGetTitle();