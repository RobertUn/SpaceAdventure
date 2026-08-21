//
// Created by unrob on 08.07.2026.
//

#include "Application.h"
#include <iostream>
#include "game/Game.h"

SDL_AppResult Application::SDL_AppInit() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't initialize SDL!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't initialize SDL ttf!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }

    // if (SDL_CreateWindowAndRenderer("hello SDL3 with cmake", 1920, 1080, 0, &window, &renderer) == false || SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN) == false) {
    //     SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't create window/renderer!", SDL_GetError(), nullptr);
    //     return SDL_APP_FAILURE;
    // }
    if (SDL_CreateWindowAndRenderer("hello SDL3 with cmake", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer) == false) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Couldn't create window/renderer!", SDL_GetError(), nullptr);
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);

    game = std::make_unique<Game>(renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
    pause_menu = std::make_unique<BaseMenu>(renderer, "Test", std::vector{GlobalEvent::CONTINUE_THIS_GAME, GlobalEvent::EXIT_APPLICATION, GlobalEvent::SETTINGS}, WINDOW_WIDTH, WINDOW_HEIGHT);

    return SDL_APP_CONTINUE;
}

SDL_AppResult Application::SDL_AppEvent(SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_KEY_DOWN:
            game->handle_event(event);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            pause_menu->handle_event(event, global_event_queue);
            break;
        default:
            break;
    }
    return SDL_APP_CONTINUE;
}


SDL_AppResult Application::SDL_AppIterate() {
    Uint64 current_time = SDL_GetTicksNS();
    float delta_time = (current_time - last_time) / 1000000000.0f;
    last_time = current_time;

    // очищаем прошлый кадр
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    game->update(delta_time);
    pause_menu->update();

    game->draw_game();
    pause_menu->draw_menu();

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void Application::SDL_AppQuit(SDL_AppResult result) {
    game.reset();
    Fonts::unload();
    TTF_Quit();

    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    std::cout << "Game Quit cleanly" << std::endl;
}
