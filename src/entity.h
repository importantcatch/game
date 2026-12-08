#ifndef ENTITY_H
#define ENTITY_H

#include <SDL3/SDL.h>

struct Position {
    int x;
    int y;
};

class Entity {
    public:
        Entity(){}
        ~Entity(){}
        
        void init();
        void draw();
        void update();
        SDL_Texture* getTexture();
        Position getPosition();
        bool setTexture(SDL_Texture* newtexture);
        bool setPosition(Position newPos);
    private:
        Position pos;
        SDL_Texture* texture;
};

#endif
