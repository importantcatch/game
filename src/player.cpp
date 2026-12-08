#include "player.h"

void Player::init(SDL_Renderer* renderer){
    createTexture("build/gs_tiger.svg", renderer);
    pos.x = 10;
    pos.y = 10;
    h = 100;
    w = 100;
}

void Player::draw(SDL_Renderer* renderer){
    SDL_FRect rect = {pos.x, pos.y, w, h};
    SDL_RenderTexture(renderer, getTexture(), NULL, &rect);
}

void Player::update(){
    
}

void Player::move(SDL_KeyboardEvent key){
    switch (key.key) {
        case SDLK_RIGHT:
            pos.x += 1;
            break;
        case SDLK_LEFT:
            pos.x -= 1;
            break;
        case SDLK_UP:
            pos.y -= 1;
            break;
        case SDLK_DOWN:
            pos.y += 1;
    }
}
