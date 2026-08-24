//
// Created by unrob on 08.07.2026.
//

#ifndef SPACE_ADVENTURE_APPLICATION_H
#define SPACE_ADVENTURE_APPLICATION_H


#include <memory>
#include <SDL3/SDL.h>
#include "game/Game.h"
#include "menu/BaseMenu.h"
#include "GlobalEvent.h"
#include "menu/Menus.h"
#include "menu/MenusSystem.hpp"

constexpr int WINDOW_WIDTH = 1920;
constexpr int WINDOW_HEIGHT = 1080;

class Application {
private:
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    float delta_time = 0.0f;
    Uint64 last_time = SDL_GetTicksNS();

    std::unique_ptr<Game> game;
    std::unique_ptr<BaseMenu> current_menu;
    ApplicationState back_state = ApplicationState::MAIN_MENU;

    std::vector<GlobalEvent> global_event_queue;
    void process_application_events();

    bool is_paused = false;
    bool exit_app = false;
public:
    Application() = default;
    ~Application() = default;

    SDL_AppResult SDL_AppInit();
    SDL_AppResult SDL_AppEvent(SDL_Event* event);
    SDL_AppResult SDL_AppIterate();
    void SDL_AppQuit(SDL_AppResult result);
};


#endif //SPACE_ADVENTURE_GAME_H