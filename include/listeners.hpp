#pragma once

#include "SDL_events.h"
#include "SDL_keycode.h"
void ppKReg(SDL_KeyboardEvent key);
bool ppKIsPressed(SDL_KeyCode k);
bool ppKIsPressed(SDL_Scancode sc);
bool ppKIsDown(SDL_KeyCode k);
bool ppKIsDown(SDL_Scancode sc);
void ppKUpdate();