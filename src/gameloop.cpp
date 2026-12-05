#include "gameloop.h"

bool GameLoop::init(AppContext* app) {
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

    // render the font to a surface
    const std::string_view text = "Hello SDL!";
    SDL_Surface* surfaceMessage = TTF_RenderText_Solid(font, text.data(), text.length(), { 255,255,255 });
    // make a texture from the surface
    messageTex = SDL_CreateTextureFromSurface(app->renderer, surfaceMessage);
    
    // we no longer need the font or the surface, so we can destroy those now.
    TTF_CloseFont(font);
    SDL_DestroySurface(surfaceMessage);

    // load the SVG
    auto svg_surface = IMG_Load((basePath / "gs_tiger.svg").string().c_str());
    imageTex = SDL_CreateTextureFromSurface(app->renderer, svg_surface);
    SDL_DestroySurface(svg_surface);

    // load jpg
    auto funnyCatSurface = IMG_Load((basePath / "funny_cat.jpg").string().c_str());
    funnyCatTex = SDL_CreateTextureFromSurface(app->renderer, funnyCatSurface);
    SDL_DestroySurface(funnyCatSurface);
    

    // get the on-screen dimensions of the text. this is necessary for rendering it
    auto messageTexProps = SDL_GetTextureProperties(messageTex);
    SDL_FRect text_rect{
            .x = 0,
            .y = 0,
            .w = float(SDL_GetNumberProperty(messageTexProps, SDL_PROP_TEXTURE_WIDTH_NUMBER, 0)),
            .h = float(SDL_GetNumberProperty(messageTexProps, SDL_PROP_TEXTURE_HEIGHT_NUMBER, 0))
    };
    
    messageDest = text_rect;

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

void GameLoop::update(AppContext* app) {
    SDL_RenderClear(app->renderer);
    // draw a color
    auto time = SDL_GetTicks() / 1000.f;
    auto red = (std::sin(time) + 1) / 2.0 * 255;
    auto green = (std::sin(time / 2) + 1) / 2.0 * 255;
    auto blue = (std::sin(time) * 2 + 1) / 2.0 * 255;
    
    // make tiger move
    auto rect = new SDL_FRect{(std::sin(time) + 1) * 100, (std::cos(time) + 1) * 100, 200, 200};
    auto rectCentre = new SDL_FRect{150, 150, 100, 100};

    SDL_SetRenderDrawColor(app->renderer, red, green, blue, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(app->renderer);
    
    // Renderer uses the painter's algorithm to make the text appear above the image, we must render the image first.
    SDL_RenderTexture(app->renderer, imageTex, NULL, rect);
    SDL_RenderTexture(app->renderer, messageTex, NULL, &messageDest);

    // Render and rotate cat
    //SDL_RenderTexture(app->renderer, funnyCatTex, NULL, rectCentre);
    SDL_RenderTextureRotated(app->renderer, funnyCatTex, NULL, rectCentre, (std::sin(time) + 1) * 180, NULL, SDL_FLIP_NONE);

    SDL_RenderPresent(app->renderer);
}

void GameLoop::handle_event(AppContext* app, SDL_Event* event) {
    
}

void GameLoop::clean(AppContext* app) {
    // prevent the music from abruptly ending.
    MIX_StopTrack(track, MIX_TrackMSToFrames(track, 1000));
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    //Mix_FreeMusic(app->music); // this call blocks until the music has finished fading
    SDL_CloseAudioDevice(app->audioDevice);
    SDL_DestroyTexture(imageTex);
    SDL_DestroyTexture(funnyCatTex);
    SDL_DestroyTexture(messageTex);
}

