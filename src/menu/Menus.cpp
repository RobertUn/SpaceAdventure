//
// Created by unrob on 23.08.2026.
//

#include "Menus.h"

#include <bits/locale_facets_nonio.h>

#include "../game/GameEvent.h"

MainMenu::MainMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::MAIN_MENU, std::vector{GlobalEventType::START_NEW_GAME,
        GlobalEventType::LOAD_GAME, GlobalEventType::RECORD_MENU, GlobalEventType::SETTINGS,
        GlobalEventType::EXIT_APPLICATION}, window_width, window_height) {
}

PauseMenu::PauseMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::PAUSE_MENU, std::vector{GlobalEventType::CONTINUE_THIS_GAME,
        GlobalEventType::SAVE_GAME, GlobalEventType::SETTINGS, GlobalEventType::RECORD_MENU, GlobalEventType::EXIT},
        window_width, window_height) {
}

GameOver::GameOver(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::GAME_OVER, std::vector{GlobalEventType::LOAD_GAME,
        GlobalEventType::EXIT, GlobalEventType::EXIT_APPLICATION},
        window_width, window_height) {
}

RecordMenu::RecordMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::RECORD_MENU , std::vector{GlobalEventType::EXIT}, window_width, window_height) {
}
