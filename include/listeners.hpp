#pragma once

#include "SDL_events.h"
#include "SDL_keycode.h"
#include "app.hpp"
void ppKReg(SDL_KeyboardEvent key);
bool ppKIsPressed(SDL_KeyCode k);
bool ppKIsPressed(SDL_Scancode sc);
bool ppKIsDown(SDL_KeyCode k);
bool ppKIsDown(SDL_Scancode sc);
void ppKUpdate();

void ppMReg(SDL_MouseMotionEvent m);
void ppMReg(SDL_MouseButtonEvent b);
void ppMReg(SDL_MouseWheelEvent w);
bool ppMIsPressed(int b);
bool ppMIsDown(int b);
vec ppMGetCO();
vec ppMGetLCO();
vec ppMGetScrl();
void ppMUpdate();