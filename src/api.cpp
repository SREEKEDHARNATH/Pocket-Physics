#include "api.hpp"
#include "SDL_error.h"
#include "SDL_image.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_ttf.h"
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

ppFont::ppFont(){

}
ppFont::ppFont(const char* file, int ptsize){
    set(file,ptsize);
}
ppFont::ppFont(TTF_Font* f){
    set(f);
}
void ppFont::set(const char* file, int ptsize){
    auto f = TTF_OpenFont(file, ptsize);
    if (!f){
        std::cerr << TTF_GetError() << "\n";
        return;
    }
    ptr.reset(f, TTF_CloseFont);
}
void ppFont::set(TTF_Font* f){
    if (f){
        ptr.reset(f, TTF_CloseFont);
    }
}
std::shared_ptr<TTF_Font> ppFont::get(){
    return ptr;
}

ppText::ppText(){

}
ppText::ppText(ppFont& f, const char* txt){
    set(f,txt);
}
void ppText::set(ppFont& f, const char* txt){
    if (std::string(txt).empty()){
        std::cerr << "in ppText set func: txt cannot be empty\n";
        return;
    }
    if (!f.get().get()){
        std::cerr << "in ppText set func: font cannot be invalid\n";
    }
    auto surf = TTF_RenderUTF8_Blended(f.get().get(), txt, {255,255,255,255});
    if (!surf){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    auto tt = SDL_CreateTextureFromSurface(ppGetRenderer(),surf);
    SDL_FreeSurface(surf);
    if (!tt){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    i.set(tt);
    r=i.r;
}
void ppText::draw(){
    i.r=r;
    i.draw();
}
std::string ppText::get(){
    return t;
}