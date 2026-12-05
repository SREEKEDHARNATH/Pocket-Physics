#include "app.hpp"
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"
#include "SDL_render.h"
#include "SDL_timer.h"
#include "SDL_ttf.h"
#include "SDL_video.h"
#include "api.hpp"
#include "box2d/box2d.h"
#include "box2d/math_types.h"
#include "box2d/types.h"
#include "listeners.hpp"
#include <iostream>
#include <ostream>
#include "SDL_image.h"
#include "physics.hpp"

SDL_Window* window=nullptr;
SDL_Renderer* renderer=nullptr;

bool handleinputs();
bool init();

void resetBody(ppBody& sqbody, vec& startpos){
    b2Body_SetTransform(sqbody.get(),startpos, b2DefaultBodyDef().rotation);
    b2Body_SetLinearVelocity(sqbody.get(), {0,0});
}
void ppRun(){
    if (!init()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    int fps=60;
    bool running=true;
    ppFont f("assets/font.ttf");
    ppWorld w;
    
    ppImage bg("assets/bg.png",false);
    ppImage sq(128,0,128,48,48);
    ppImage whiteline(255,255,255,ppGetD().w,4);
    whiteline.r.y=640;
    vec startpos={96,96};
    ppBody sqbody(w, startpos, {48/32,48/32}, b2_dynamicBody);
    bool go=false;

    SDL_ShowWindow(window);
    while (running){
        running=handleinputs();
        if (go){
            w.sim();
        }

        if (sqbody.getPos().y > 640){
            go=false;
            resetBody(sqbody, startpos);
        }
        if (ppMIsDown(SDL_BUTTON_LEFT)){
            if (ppMGetLCO() != ppMGetCO()){
                vec pos=ppMGetCO();
                pos.x-=24;
                pos.y-=24;
                if (pos.y < 97 && pos.y > 0){
                    startpos=pos;
                    resetBody(sqbody, startpos);
                }
            }
        }

        sq.r.x=sqbody.getPos().x;
        sq.r.y=sqbody.getPos().y;
        if (ppKIsPressed(SDLK_g)){
            go = !go;
            if (!go){
                resetBody(sqbody,startpos);
            }
        }
        SDL_RenderClear(renderer);
        bg.draw();
        {
            auto r = whiteline.r;
            whiteline.r.y=96+48;
            whiteline.draw();
            whiteline.r.y=0;
            whiteline.draw();
            whiteline.r=r;
            whiteline.draw();
        }
        sq.draw();
        SDL_RenderPresent(renderer);

        ppKUpdate();
        ppMUpdate();
        SDL_Delay(1000.0/fps);
    }
}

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