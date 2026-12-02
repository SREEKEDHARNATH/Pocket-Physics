#include "api.hpp"
#include "SDL_error.h"
#include "SDL_image.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "app.hpp"
#include <iostream>

ppImage::ppImage(){

}

ppImage::ppImage(const char* file, bool autoset){
    set(file,autoset);
}
ppImage::ppImage(Uint8 rd,Uint8 g, Uint8 b, Uint16 w, Uint16 h,bool autoset){
    set(rd,g,b,w,h,autoset);
}
ppImage::ppImage(SDL_Texture* tex, bool autoset){
    set(tex,autoset);
}
        
void ppImage::set(const char* file, bool autoset){
    auto t = IMG_LoadTexture(ppGetRenderer(),file);
    if (!t){
        std::cerr << IMG_GetError() << "\n";
        return;
    }
    ptr.reset(t, SDL_DestroyTexture);
    if (autoset){
        setD();
    }
}
void ppImage::set(Uint8 rd,Uint8 g, Uint8 b, Uint16 w, Uint16 h,bool autoset){
    auto surf = SDL_CreateRGBSurface(0, w, h, 32, 0,0,0,0);
    if (!surf){
        std::cerr << SDL_GetError();
        return;
    }
    auto colour = SDL_MapRGB(surf->format, rd, g, b);
    SDL_FillRect(surf, NULL, colour);
    auto t = SDL_CreateTextureFromSurface(ppGetRenderer(), surf);
    SDL_FreeSurface(surf);
    if (!t){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    ptr.reset(t, SDL_DestroyTexture);
    if (autoset){
        setD();
    }
}
void ppImage::set(SDL_Texture* tex, bool autoset){
    if (tex){
        ptr.reset(tex, SDL_DestroyTexture);
        if (autoset){
            setD();
        }
    }
}

void ppImage::setD(){
    if (get().get()){
        SDL_QueryTexture(get().get(), NULL, NULL, &r.w, &r.h);
    }
}
void ppImage::draw(){
    if (get().get()){
        if (r.w == 0 || r.h == 0){
            SDL_RenderCopy(ppGetRenderer(), get().get(), NULL, NULL);
        }
        else {
            SDL_RenderCopy(ppGetRenderer(), get().get(), NULL, &r);
        }
    }
}
std::shared_ptr<SDL_Texture> ppImage::get(){
    return ptr;
}