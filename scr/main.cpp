#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Application.h"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char* argv[]) {
    // Создаем экземпляр Application в куче и сохраняем в appstate
    auto* app = new Application();
    *appstate = app;
    return app->SDL_AppInit();
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    auto* app = static_cast<Application*>(appstate);
    return app->SDL_AppEvent(event);
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    auto* app = static_cast<Application*>(appstate);
    return app->SDL_AppIterate();
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    if (appstate) {
        auto* app = static_cast<Application*>(appstate);
        app->SDL_AppQuit(result);
        delete app;
    }
}

int SDL_main(int argc, char* argv[]) {
    SDL_EnterAppMainCallbacks(argc, argv, SDL_AppInit, SDL_AppIterate, SDL_AppEvent, SDL_AppQuit);
    return 0;
}