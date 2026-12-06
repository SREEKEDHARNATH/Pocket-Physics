#pragma once
#include "SDL_ttf.h"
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

class ppFont{
    std::shared_ptr<TTF_Font> ptr;
    public:
        ppFont();
        ppFont(const char* file, int ptsize=32);
        ppFont(TTF_Font* f);
        void set(const char* file, int ptsize=32);
        void set(TTF_Font* f);
        std::shared_ptr<TTF_Font> get();
};

class ppText{
    std::string t;
    ppImage i;
    public:
        SDL_Rect r={0,0,0,0};
        ppText();
        ppText(ppFont& f, const char* txt);
        void set(ppFont& f, const char* txt);
        void draw();
        std::string get();
};