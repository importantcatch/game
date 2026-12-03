#pragma once
#ifndef game_h
#define game_h
#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_main.h>
#include <iostream>

class Game {

public:
    Game(){}
    ~Game(){}
    
    void init(const char* title, int xpos, int ypos, int width, int height, bool fullscreen);
    
    void handle_event();
    void update();
    void render();
    void clean();
    
    bool running() {return isrunning;}
    
private:
    bool isrunning;
    SDL_Window* window;
    SDL_Renderer* renderer;
};

#endif
