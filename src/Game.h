#pragma once
#ifndef Game_h
#define Game_h

#include <SDL2/SDL.h>
#include <iostream>

class Game {

public:
  Game();
  ~Game();
  
  void init(const char* title, int xpos, int ypos, int width, int height, bool fullscreen);
  
  void eventhandle();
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
