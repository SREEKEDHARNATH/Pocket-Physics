#include "app.hpp"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include "api.hpp"
#include "box2d/box2d.h"
#include "box2d/math_types.h"
#include "box2d/types.h"
#include "listeners.hpp"
#include <iostream>
#include "physics.hpp"
#include <format>

bool handleinputs();
bool init();

void resetBody(ppBody& sqbody, vec& startpos){
    b2Body_SetTransform(sqbody.get(),startpos, b2DefaultBodyDef().rotation);
    b2Body_SetLinearVelocity(sqbody.get(), {0,0});
}
void registerKey(SDL_KeyCode k, bool state=SDL_PRESSED){
    SDL_KeyboardEvent key;
    key.keysym.scancode=SDL_GetScancodeFromKey(k);
    key.state=state;
    ppKReg(key);
}
void registerbutton(Uint8 b, bool state=SDL_PRESSED){
    if (b < 4 && b > 0){
        SDL_MouseButtonEvent m;
        m.button=b;
        m.state=state;
        ppMReg(m);
    }
}

class slider{
    int max;
    vec pos;
    ppText t,title;
    ppImage line,button,bg;
    float redu=1;
    void setTxtPos(){
        t.r.x=pos.x+max+8;
        t.r.y=pos.y;
    }
    public:
        float cur=1;
        slider(ppFont& f,vec p, Uint16 mx, std::string tit,float reducer=1){
            title.set(f, tit.c_str());
            redu=reducer;
            pos=p;
            max=mx;
            bg.set(224, 197, 20, max, 32);
            line.set(255, 255, 255, max, 6);
            button.set(0,255,0,16,16);
            bg.r.x=p.x;
            bg.r.y=p.y;
            
            line.r.x=p.x;
            line.r.y=p.y+16;
            
            button.r.x=p.x;
            button.r.y=p.y+12;

            title.r.x=pos.x;
            title.r.y=pos.y-(ppGetD().h-pos.y);
            setTxtPos();
        }
        void update(ppFont& f){
            auto stcur = std::format("{:.1f}", cur);
            if (t.get() != stcur){
                t.set(f, stcur.c_str());
                setTxtPos();
            }
            static bool touched=true;
            SDL_Rect mouse = {ppMGetCO().x,ppMGetCO().y,1,1};
            if (ppMIsDown(SDL_BUTTON_LEFT)){
                if (SDL_HasIntersection(&mouse,&line.r) || SDL_HasIntersection(&mouse,&button.r) || touched){
                    touched=true;
                    if ((mouse.x < (pos.x+max)) && (mouse.x > pos.x)){
                        button.r.x=mouse.x;
                        cur = (((button.r.x-pos.x)/((float)max))*100)/redu;
                        if (cur<1){
                            cur=1;
                        }
                    }
                }
            }
            else {
                touched = false;
            }
        }
        void draw(){
            bg.draw();
            t.draw();
            line.draw();
            title.draw();
            button.draw();
        }
};
void ppRun(int argc, char** argv){
    if (!init()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    bool sliderlimit=true;
    for (int i=1;i<argc;i++){
        if (std::string(argv[i]) == "-nolimit"){
            sliderlimit=false;
        }
    }
    int fps=60;
    bool running=true;
    ppFont f("assets/font.ttf");
    ppWorld w;
    
    vec startpos={96,96};
    
    ppText time(f, "0");
    ppImage clock("assets/images/clock.png");

    int cur=0;
    ppImage bgs[5];
    bgs[0].set("assets/images/bg.png",false);
    bgs[1].set("assets/images/bg2.png",false);
    bgs[2].set("assets/images/bg3.png",false);
    bgs[3].set("assets/images/bg4.png",false);
    bgs[4].set("assets/images/bg5.png",false);
    
    ppImage sq(128,0,128,48,48);
    ppImage goPic("assets/images/go.png");
    ppImage whiteline(255,255,255,ppGetD().w,4);
    ppBody sqbody(w, startpos, {48/32,48/32}, b2_dynamicBody);
    
    goPic.r.x=ppGetD().w-goPic.r.w;
    goPic.r.y=ppGetD().h-goPic.r.h;
    time.r.x=(goPic.r.x-clock.r.w)+(time.r.w/2);
    time.r.y=ppGetD().y-clock.r.h;
    clock.r.x=goPic.r.x-clock.r.w;
    clock.r.y=ppGetD().y-clock.r.h;
    whiteline.r.y=640;
    
    bool go=false;
    bool touched=false;

    auto ticks=SDL_GetTicks64();
    slider s(f,{0,ppGetD().h-40}, 200,"Gravity",((sliderlimit) ? 5 : 0.039));
    int allowedwhiteliney=96;
    SDL_ShowWindow(ppGetWindow());
    while (running){
        running=handleinputs();
        if (ppKIsPressed(SDLK_1)){
            cur=0;
        }
        else if (ppKIsPressed(SDLK_2)){
            cur=1;
        }
        else if (ppKIsPressed(SDLK_3)){
            cur=2;
        }
        else if (ppKIsPressed(SDLK_4)){
            cur=3;
        }
        else if (ppKIsPressed(SDLK_5)){
            cur=4;
        }
        
        if (go){
            w.sim();
        }
        else {
            s.update(f);
            if (b2World_GetGravity(w.get()).y != s.cur){
                b2World_SetGravity(w.get(), {0,s.cur});
            }
            if (ppKIsPressed(SDLK_UP)){
                if (allowedwhiteliney > 96){
                    allowedwhiteliney-=20;
                    if(sq.r.y > allowedwhiteliney){
                        sq.r.y=allowedwhiteliney;
                        startpos=vec(sq.r.x,sq.r.y);
                        resetBody(sqbody,startpos);
                    }
                }
            }
            if (ppKIsPressed(SDLK_DOWN)){
                if (allowedwhiteliney < 326){
                    allowedwhiteliney+=20;
                }
            }
            if (ppKIsPressed(SDLK_r)){
                allowedwhiteliney=96;
                if(sq.r.y > allowedwhiteliney){
                    sq.r.y=allowedwhiteliney;
                    startpos=vec(sq.r.x,sq.r.y);
                    resetBody(sqbody,startpos);
                }
            }
        }
        SDL_Rect mouse = {ppMGetCO().x,ppMGetCO().y,1,1};
        if (sqbody.getPos().y > 640){
            registerKey(SDLK_g);
        }
        if (ppMIsDown(SDL_BUTTON_LEFT)){
            static int frames=0;
            if (SDL_HasIntersection(&sq.r,&mouse) || touched){
                touched=true;
                if ((ppMGetCO().y-24 < allowedwhiteliney+1) && ((ppMGetCO().x-24 < 1) || (ppMGetCO().x-24 > ppGetD().w))){
                    frames++;
                    if (frames>30){
                        touched=SDL_HasIntersection(&sq.r,&mouse);
                        frames=0;
                    }
                }
                if ((ppMGetLCO().x != ppMGetCO().x) || (ppMGetLCO().y != ppMGetCO().y)){
                    vec pos=ppMGetCO();
                    pos.x-=24;
                    pos.y-=24;
                    if (!(pos.y < allowedwhiteliney+1 && pos.y > 0)){
                        if (pos.y < 1){
                            pos.y=1;
                        }
                        else {
                            pos.y=allowedwhiteliney;
                        }
                    }
                    else {
                        resetBody(sqbody, startpos);
                    }
                    if (!(pos.x < ppGetD().w && pos.x > 0)){
                        if (pos.x < 1){
                            pos.x=1;
                        }
                        else {
                            pos.x=ppGetD().w-48;
                        }
                    }
                    startpos=pos;
                    resetBody(sqbody, startpos);
                }
            }
        }
        else {
            touched=false;
        }
        sq.r.x=sqbody.getPos().x;
        sq.r.y=sqbody.getPos().y;
        if ((ppMIsPressed(SDL_BUTTON_LEFT) && SDL_HasIntersection(&goPic.r, &mouse)) || ppKIsPressed(SDLK_g)){
            go = !go;
            if (!go){
                resetBody(sqbody,startpos);
                time.set(f,std::format("{:.2f} {}",(SDL_GetTicks64()-ticks)/1000.0f,"s").c_str());
                time.r.x=(goPic.r.x-clock.r.w);//+(time.r.w/2);
                time.r.y=ppGetD().y-clock.r.h;
            }
            else {
                ticks=SDL_GetTicks64();
            }
        }
        SDL_RenderClear(ppGetRenderer());
        bgs[cur].draw();
        {
            auto r = whiteline.r;
            whiteline.r.y=allowedwhiteliney+48;
            whiteline.draw();
            whiteline.r.y=0;
            whiteline.draw();
            whiteline.r=r;
            whiteline.draw();
        }
        goPic.draw();
        s.draw();
        clock.draw();
        time.draw();
        sq.draw();
        SDL_RenderPresent(ppGetRenderer());

        ppKUpdate();
        ppMUpdate();
        SDL_Delay(1000.0f/fps);
    }
}