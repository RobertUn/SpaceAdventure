#include <iostream>
#include <SDL3/SDL.h>

#include <SDL3/SDL_main.h>
#include "Game.h"

static SDL_Window *window = nullptr;
static SDL_Renderer *renderer = nullptr;
std::unique_ptr<Game> game;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't initialize SDL!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    if (SDL_CreateWindowAndRenderer("hello SDL3 with cmake", 800, 450, 0, &window, &renderer) == false) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't create window/renderer!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    game = std::make_unique<Game>(renderer);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, const SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_KEY_DOWN:
            // здесь мы должны перебрасывать кнопки в Game()
            if (event->key.key == SDLK_ESCAPE) {
                return SDL_APP_SUCCESS;
            }
        default:
            break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    game->draw_game();
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    // SDL will clean up the window/renderer for us.
}

int SDL_main(int argc, char* argv[]) {
    SDL_EnterAppMainCallbacks(argc, argv, SDL_AppInit, SDL_AppIterate, reinterpret_cast<SDL_AppEvent_func>(SDL_AppEvent), SDL_AppQuit);
    return 0;
}