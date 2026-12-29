#ifndef PLATFORM_H
#define PLATFORM_H

#include "entity.h"

class Platform: public Entity {
    public:
        Platform(){}
        ~Platform(){}
    
        void init();
        SDL_Rect getRect();
        void setRect();
    private:
        SDL_Rect rect;
};

#endif