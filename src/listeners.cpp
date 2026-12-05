#include "listeners.hpp"
#include "SDL_events.h"
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"
#include "app.hpp"
#define MXKEYS SDL_NUM_SCANCODES

bool keys[MXKEYS]={false};
bool prvkeys[MXKEYS]={false};

void ppKReg(SDL_KeyboardEvent key){
    auto sc = key.keysym.scancode;
    if (sc > 0 && sc < MXKEYS){
        keys[sc]=(key.state==SDL_PRESSED);
    }
}
bool ppKIsPressed(SDL_KeyCode k){
    return ppKIsPressed(SDL_GetScancodeFromKey(k));
}
bool ppKIsPressed(SDL_Scancode sc){
    if (sc > 0 && sc < MXKEYS){
        return (keys[sc] && !prvkeys[sc]);
    }
    return false;
}
bool ppKIsDown(SDL_KeyCode k){
    return ppKIsDown(SDL_GetScancodeFromKey(k));
}
bool ppKIsDown(SDL_Scancode sc){
    if (sc > 0 && sc < MXKEYS){
        return keys[sc];
    }
    return false;
}
void ppKUpdate(){
    for (int i=1;i<MXKEYS;i++){
        prvkeys[i]=keys[i];
    }
}

bool buttons[3]={false};
bool prvbuttons[3]={false};
int x=0,y=0;
int lastx=0,lasty=0;
float scrlx=0,scrly=0;

void ppMReg(SDL_MouseMotionEvent m){
    lastx=x;
    lasty=y;
    x=m.x;
    y=m.y;
}
void ppMReg(SDL_MouseButtonEvent b){
    auto bu = b.button;
    if (bu > 0 && bu < 4){
        buttons[bu]=(b.state==SDL_PRESSED);
    }
}
void ppMReg(SDL_MouseWheelEvent w){
    scrlx=w.preciseX;
    scrly=w.preciseY;
    if (w.direction == SDL_MOUSEWHEEL_FLIPPED){
        scrlx*=-1;
        scrly*=-1;
    }
}
bool ppMIsPressed(int b){
    if (b > 0 && b < 4){
        return buttons[b] && !prvbuttons[b];
    }
    return false;
}
bool ppMIsDown(int b){
    if (b > 0 && b < 4){
        return buttons[b];
    }
    return false;
}
vec ppMGetCO(){
    return {x,y};
}
vec ppMGetLCO(){
    return {lastx,lasty};
}
vec ppMGetScrl(){
    return {(int)scrlx,(int)scrly};
}
void ppMUpdate(){
    static int times=0;
    if (!(ppMGetLCO() == ppMGetCO())){
        times++;
    }
    if (times==60){
        lastx=x;
        lasty=y;
        times=0;
    }
    if (ppMIsPressed(SDL_BUTTON_MIDDLE)){
        scrlx=0;
        scrly=0;
    }
    for (int i=0;i<3;i++){
        prvbuttons[i]=buttons[i];
    }
}