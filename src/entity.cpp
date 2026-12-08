#include "entity.h"

SDL_Texture* Entity::getTexture() 
{
    return texture;
}

Position Entity::getPosition()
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

bool Entity::createTexture(std::string filepath, SDL_Renderer* renderer)
{
    auto svg_surface = IMG_Load(filepath.c_str());
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, svg_surface);
    SDL_DestroySurface(svg_surface);
    return setTexture(tex);
}

bool Entity::setPosition(Position newPos)
{
    pos = newPos;
    return true;
}

