#include "entity.h"

SDL_Texture* Entity::getTexture() 
{
    return texture;
}

Position* Entity::getPosition()
{
    return pos;
}

bool Entity::setTexture(SDL_Texture* newTexture)
{
    if (!newTexture)
    {
        SDL_Log("new texture error");
        return false;
    }
    texture = newTexture;
    return true;
}

bool Entity::setPosition(Position* newPos)
{
    if (!newPos)
    {
        SDL_Log("new position error");
        return false;
    }
    pos = newPos;
    return true;
}