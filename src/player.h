#ifndef player_H
#define player_H

#include "entity.h"

class Player : Entity {
    public:
        Player(){}
        ~Player(){}
        
        void init(SDL_Renderer* renderer);
        void draw(SDL_Renderer* renderer);
        void update();
        void move();
    private:
        int w, h;
};

#endif
