#include "gameloop.h"

Scene *scene = new Scene();

bool GameLoop::init(AppContext* app) {
    return scene->init(app);
}

void GameLoop::tick(AppContext* app) {
    scene->update(app);
    scene->render(app);
}

void GameLoop::handle_event(AppContext* app, SDL_Event* event) {
    scene->handle_input(app, event);
}

void GameLoop::clean(AppContext* app) {
    scene->clean(app);
}

