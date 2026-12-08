#ifndef player_H
#define player_H

#include "entity.h"

class Player : Entity {
    public:
        Player(){}
        ~Player(){}
        
        void init();
        void draw(SDL_Renderer* renderer);
        void update();
        void move();
};

#endif
