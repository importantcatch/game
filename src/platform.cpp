#include "platform.h"

SDL_Rect Platform::getRect() 
{
    return rect;
}

void Platform::setRect()
{
    rect = {
        .x = 10,
        .y = 10,
        .w = 200,
        .h = 50
    };
}