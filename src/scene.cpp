#include "scene.h"

bool Scene::init(AppContext* app)
{
    // load the font
#if __ANDROID__
    std::filesystem::path basePath = "";   // on Android we do not want to use basepath. Instead, assets are available at the root directory.
#else
    auto basePathPtr = SDL_GetBasePath();
     if (not basePathPtr){
        return false;
    }
     const std::filesystem::path basePath = basePathPtr;
#endif
    const auto fontPath = basePath / "Inter-VariableFont.ttf";
    TTF_Font* font = TTF_OpenFont(fontPath.string().c_str(), 36);
    if (not font) {
        return false;
    }

    SDL_Log(basePath.string().c_str());
    
    entityArr[0] = new Entity();
    entityArr[1] = new Entity();
    entityArr[2] = new Entity();
    entityArr[3] = new Player();
    
    ((Player*)entityArr[3])->init(app->renderer);

    // render the font to a surface
    const std::string_view text = "Hello SDL!";
    SDL_Surface* surfaceMessage = TTF_RenderText_Solid(font, text.data(), text.length(), { 255,255,255 });
    
    // make a texture from the surface
    entityArr[0]->setTexture(SDL_CreateTextureFromSurface(app->renderer, surfaceMessage));
    
    // we no longer need the font or the surface, so we can destroy those now.
    TTF_CloseFont(font);
    SDL_DestroySurface(surfaceMessage);

    // load the SVG
    auto svg_surface = IMG_Load((basePath / "gs_tiger.svg").string().c_str());
    entityArr[1]->setTexture(SDL_CreateTextureFromSurface(app->renderer, svg_surface));
    SDL_DestroySurface(svg_surface);

    // load jpg
    auto funnyCatSurface = IMG_Load((basePath / "funny_cat.jpg").string().c_str());
    entityArr[2]->setTexture(SDL_CreateTextureFromSurface(app->renderer, funnyCatSurface));
    SDL_DestroySurface(funnyCatSurface);
    

    // get the on-screen dimensions of the text. this is necessary for rendering it
    auto messageTexProps = SDL_GetTextureProperties(entityArr[0]->getTexture());
    // initiating positions of entities
    Position pos = {0, 0};
    entityArr[0]->setPosition(pos);

    messageDest = {
            .x = float(entityArr[0]->getPosition().x),
            .y = float(entityArr[0]->getPosition().y),
            .w = float(SDL_GetNumberProperty(messageTexProps, SDL_PROP_TEXTURE_WIDTH_NUMBER, 0)),
            .h = float(SDL_GetNumberProperty(messageTexProps, SDL_PROP_TEXTURE_HEIGHT_NUMBER, 0))
    };

    // init SDL Mixer
    MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (mixer == nullptr) {
        return false;
    }
    
    track = MIX_CreateTrack(mixer);

    // load the music
    auto musicPath = basePath / "the_entertainer.ogg";
    auto music = MIX_LoadAudio(mixer,musicPath.string().c_str(),false);
    if (not music) {
        return false;
    }

    // play the music (does not loop)
    MIX_SetTrackAudio(track, music);
    MIX_PlayTrack(track, NULL);
    
    return true;
}

void Scene::handle_input(AppContext* app, SDL_Event* event) 
{
    if (event->type == SDL_EVENT_KEY_DOWN){
      ((Player*)entityArr[3])->move(event->key);
    }
}

void Scene::update(AppContext* app)
{
    // for all entities do entity.update()
}

void Scene::render(AppContext* app) 
{
    SDL_RenderClear(app->renderer);
    
    int width, height;
    SDL_GetWindowSize(app->window, &width, &height);
    
    // draw a color
    auto time = SDL_GetTicks() / 1000.f;
    auto red = (std::sin(time) + 1) / 2.0 * 255;
    auto green = (std::sin(time / 2) + 1) / 2.0 * 255;
    auto blue = (std::sin(time) * 2 + 1) / 2.0 * 255;
    
    // make tiger move
    auto rect = new SDL_FRect{(std::sin(time) + 1) * 100, (std::cos(time) + 1) * 100, 200, 200};

    auto rectCentre = new SDL_FRect{
        .x = roundf(width / 2), 
        .y = roundf(height/2), 
        .w = 200, 
        .h = 200};

    SDL_SetRenderDrawColor(app->renderer, red, green, blue, SDL_ALPHA_OPAQUE);

    //SDL_Log(std::to_string(messageDest.x).c_str());
    // Renderer uses the painter's algorithm to make the text appear above the image, we must render the image first.
    SDL_RenderTexture(app->renderer, entityArr[1]->getTexture(), NULL, rect);
    
    
    bool test = SDL_RenderTexture(app->renderer, entityArr[0]->getTexture(), NULL, &messageDest);
    if (!test) SDL_Log("failed to render text");    
    // Render and rotate cat
    SDL_RenderTextureRotated(app->renderer, entityArr[2]->getTexture(), NULL, rectCentre, (std::sin(time) + 1) * 360, NULL, SDL_FLIP_NONE);
    
    ((Player*)entityArr[3])->draw(app->renderer);
    
    SDL_RenderPresent(app->renderer);
}

void Scene::clean(AppContext* app)
{
    // prevent the music from abruptly ending.
    MIX_StopTrack(track, MIX_TrackMSToFrames(track, 1000));
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    //Mix_FreeMusic(app->music); // this call blocks until the music has finished fading
    SDL_CloseAudioDevice(app->audioDevice);
    for (Entity* entity: entityArr)
    {
        SDL_DestroyTexture(entity->getTexture());
    }
}

