#pragma once

#include "SDL_render.h"
#include <memory>
class ppImage{
    std::shared_ptr<SDL_Texture> ptr;
    public:
        SDL_Rect r = {0,0,0,0};
        ppImage();
        ppImage(const char* file, bool autoset=true);
        ppImage(Uint8 rd,Uint8 g, Uint8 b, Uint16 w, Uint16 h,bool autoset=true);
        ppImage(SDL_Texture* tex, bool autoset=true);
        
        void set(const char* file, bool autoset=true);
        void set(Uint8 rd,Uint8 g, Uint8 b, Uint16 w=32, Uint16 h=32,bool autoset=true);
        void set(SDL_Texture* tex, bool autoset=true);
              
        void setD();
        void draw();
        std::shared_ptr<SDL_Texture> get();
};