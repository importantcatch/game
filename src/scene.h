#ifndef SCENE_H
#define SCENE_H

#include "context.h"
#include "entity.h"
#include "player.h"
#include <filesystem>
#include <thread>
#include <cmath>
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_image/SDL_image.h>

class Scene {
    public:
        Scene(){}
        ~Scene(){}

        bool init(AppContext* app);
        void handle_input(AppContext* app, SDL_Event* event);
        void update(AppContext* app);
        void render(AppContext* app);
        void clean(AppContext* app);
    private:
        SDL_FRect messageDest;
        MIX_Track* track;
        Entity* entityArr[1000];
};

#endif
