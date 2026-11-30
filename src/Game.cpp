#include "Game.h"

Game::Game() {}
Game::~Game() {}

void Game::init(const char* title, int xpos, int ypos, int width, int height, bool fullscreen) {
  int fs = 0;
  if (fullscreen) {
    fs = SDL_WINDOW_FULLSCREEN;
  }
  
  if (SDL_Init(SDL_INIT_VIDEO)) {
    std::cout << "SDL failed to initialise" << std::endl;
    isrunning = false;
    return;
  }
  
  window = SDL_CreateWindow(title, xpos, ypos, width, height, fs);
  
  renderer = SDL_CreateRenderer(window, -1, 0);
  
  if (window && renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    std::cout << "SDL Initialised" << std::endl;
    isrunning = true;
  } else {
    std::cout << "SDL failed to make window or renderer" << std::endl;
    isrunning = false;
    return;
  }
}

void Game::eventhandle() {
  SDL_Event event;
  SDL_PollEvent(&event);
  
  switch (event.type) {
    case SDL_QUIT:
      isrunning = false;
  }
}

void Game::update() {}

void Game::render() {
  SDL_RenderClear(renderer);
  
  SDL_RenderPresent(renderer);
}

void Game::clean() {
  SDL_DestroyWindow(window);
  SDL_DestroyRenderer(renderer);
  SDL_Quit();
  std::cout << "Cleaned Game" << std::endl;
}
