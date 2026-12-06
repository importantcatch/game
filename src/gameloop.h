#ifndef gameloop_H
#define gameloop_H

#include "context.h"
#include "scene.h"

class GameLoop{
    public:
        GameLoop(){}
        ~GameLoop(){}
        
        bool init(AppContext* app);
        void tick(AppContext* app);
        void handle_event(AppContext* app, SDL_Event* event);
        void clean(AppContext* app);
};

#endif
