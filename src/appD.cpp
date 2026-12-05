#include "app.hpp"
#include "SDL_render.h"
#include "SDL_video.h"
#include <ostream>
#include "SDL_events.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "listeners.hpp"

SDL_Window* window=nullptr;
SDL_Renderer* renderer=nullptr;

bool handleinputs(){
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                return false;
                break;
            case SDL_KEYUP:
            case SDL_KEYDOWN:
                ppKReg(e.key);
                break;
            case SDL_MOUSEMOTION:
                ppMReg(e.motion);
                break;
            case SDL_MOUSEWHEEL:
                ppMReg(e.wheel);
                break;
            case SDL_MOUSEBUTTONUP:
            case SDL_MOUSEBUTTONDOWN:
                ppMReg(e.button);
                break;
        }
    }
    if (ppKIsPressed(SDLK_ESCAPE)){
        return false;
    }
    return true;
}
bool init(){
    int img_flags=IMG_INIT_PNG | IMG_INIT_JPG;
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if ((IMG_Init(img_flags) & img_flags) != img_flags){
        return false;
    }
    if (TTF_Init()){
        return false;
    }
    if (!(window = SDL_CreateWindow(ppGetTitle(), ppGetCo().x,ppGetCo().y,ppGetD().x,ppGetD().y,SDL_WINDOW_HIDDEN))){
        return false;
    }
    if (!(renderer = SDL_CreateRenderer(window,-1,0))){
        return false;
    }
    return true;
}
void ppQuit(){
    if (renderer){
        SDL_DestroyRenderer(renderer);
    }
    if (window){
        SDL_DestroyWindow(window);
    }
    IMG_Quit();
    SDL_Quit();
}
SDL_Window* ppGetWindow(){
    return window;
}
SDL_Renderer* ppGetRenderer(){
    return renderer;
}
vec ppGetD(){
    return {1280,720};
}
vec ppGetCo(){
    return {SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED};
}
const char* ppGetTitle(){
    return "Pocket-Phyics";
}

vec::vec(int x1, int y1){
    x=x1;
    y=y1;
}
vec::vec(const b2Vec2& v){
    x=v.x*32;
    y=v.y*32;
}
vec::operator b2Vec2() const{
    b2Vec2 b2;
    b2.x=x/32.0f;
    b2.y=y/32.0f;
    return b2;
}
vec& vec::operator=(const b2Vec2& v){
    x=v.x*32;
    y=v.y*32;
    return *this;
}
void vec::set(b2Vec2 b2){
    x=b2.x*32;
    y=b2.y*32;
}
bool vec::operator==(vec v){
    return ((x==v.x) && (y==v.y));
}
std::ostream& operator<<(std::ostream& os, const vec& v){
    os << "(X:- " << v.x << ", Y:- " << v.y << ")\n";
    return os;
}