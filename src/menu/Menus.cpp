//
// Created by unrob on 23.08.2026.
//

#include "Menus.h"

#include "../game/GameEvent.h"

MainMenu::MainMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::MAIN_MENU, std::vector{GlobalEvent::START_NEW_GAME,
        GlobalEvent::LOAD_GAME, GlobalEvent::RECORD_MENU, GlobalEvent::SETTINGS,
        GlobalEvent::EXIT_APPLICATION}, window_width, window_height) {
}

PauseMenu::PauseMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::PAUSE_MENU, std::vector{GlobalEvent::CONTINUE_THIS_GAME,
        GlobalEvent::SAVE_GAME, GlobalEvent::SETTINGS, GlobalEvent::RECORD_MENU, GlobalEvent::EXIT},
        window_width, window_height) {
}

GameOver::GameOver(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::GAME_OVER, std::vector{GlobalEvent::LOAD_GAME,
        GlobalEvent::EXIT, GlobalEvent::EXIT_APPLICATION},
        window_width, window_height) {
}

SettingsMenu::SettingsMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::SETTINGS , std::vector{GlobalEvent::EXIT}, window_width, window_height) {
}

RecordMenu::RecordMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::RECORD_MENU , std::vector{GlobalEvent::EXIT}, window_width, window_height) {
}

EndGame::EndGame(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::END_GAME , std::vector{GlobalEvent::EXIT}, window_width, window_height) {
}
