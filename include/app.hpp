#pragma once
#include "SDL_render.h"
#include "SDL_video.h"
#include "box2d/math_types.h"
#include <ostream>

struct vec{
    union {
        int x=0;
        int w;
        int p;
        int m;
    };
    union {
        int y=0;
        int h;
        int q;
        int n;
    };
    vec() = default;
    vec(int x, int y);
    vec(const b2Vec2& v);
    void set(b2Vec2 b2);
    operator b2Vec2() const;
    vec& operator=(const b2Vec2& v);
    bool operator==(vec v);
};
std::ostream& operator<<(std::ostream& os, const vec& v);
void ppRun(int argc, char** argv);
void ppQuit();
SDL_Window* ppGetWindow();
SDL_Renderer* ppGetRenderer();
vec ppGetD();
vec ppGetCo();
const char* ppGetTitle();