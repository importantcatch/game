#ifndef gameloop_H
#define gameloop_H

#include "context.h"
#include <filesystem>
#include <thread>
#include <cmath>
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_image/SDL_image.h>

class GameLoop{
    public:
        GameLoop(){}
        ~GameLoop(){}
        
        bool init(AppContext* app);
        void update(AppContext* app);
        void handle_event(AppContext* app, SDL_Event* event);
        void clean(AppContext* app);
    private:
        SDL_Texture* messageTex, *imageTex, *funnyCatTex;
        SDL_FRect messageDest;
        MIX_Track* track;
};

#endif
