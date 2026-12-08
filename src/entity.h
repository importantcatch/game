#ifndef ENTITY_H
#define ENTITY_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

struct Position {
    int x;
    int y;
};

class Entity {
    public:
        Entity(){}
        ~Entity(){}
        
        void init(SDL_Renderer* renderer){};
        void draw(SDL_Renderer* renderer){};
        void update(){};
        SDL_Texture* getTexture();
        Position getPosition();
        bool setTexture(SDL_Texture* newtexture);
        bool createTexture(std::string filepath, SDL_Renderer* renderer);
        bool setPosition(Position newPos);
    protected:
        Position pos;
        SDL_Texture* texture;
};

#endif
