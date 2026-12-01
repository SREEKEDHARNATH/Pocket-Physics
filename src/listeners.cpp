#include "listeners.hpp"
#include "SDL_events.h"
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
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