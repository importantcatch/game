#ifndef player_H
#define player_H

#include "entity.h"

class Player : public Entity {
    public:
        Player(){}
        ~Player(){}
        
        void init(SDL_Renderer* renderer);
        void draw(SDL_Renderer* renderer);
        void update();
        void move(SDL_KeyboardEvent key);
    private:
        int w, h;
};

#endif
