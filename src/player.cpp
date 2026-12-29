#include "player.h"
#include <filesystem>


void Player::init(SDL_Renderer* renderer){
    #if __ANDROID__
        std::filesystem::path basePath = "";   // on Android we do not want to use basepath. Instead, assets are available at the root directory.
    #else
        auto basePathPtr = SDL_GetBasePath();
        if (not basePathPtr){
            SDL_Log("basePath error");
        }
        const std::filesystem::path basePath = basePathPtr;
    #endif

    const auto texturePath = basePath / "gs_tiger.svg";
    createTexture(texturePath.string().c_str(), renderer);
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
