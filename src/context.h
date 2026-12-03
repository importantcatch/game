#ifndef context_H
#define context_H

#include <SDL3/SDL.h>

struct AppContext {
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_AudioDeviceID audioDevice;
    SDL_AppResult app_quit = SDL_APP_CONTINUE;
};

#endif
