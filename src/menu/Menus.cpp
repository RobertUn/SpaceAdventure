//
// Created by unrob on 23.08.2026.
//

#include "Menus.h"

#include "../game/GameEvent.h"

MainMenu::MainMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, "Main menu", std::vector{GlobalEvent::START_NEW_GAME,
        GlobalEvent::LOAD_GAME, GlobalEvent::RECORD_MENU, GlobalEvent::SAVE_GAME,
        GlobalEvent::EXIT_APPLICATION}, window_width, window_height) {
}

PauseMenu::PauseMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, "Pause menu", std::vector{GlobalEvent::CONTINUE_THIS_GAME,
        GlobalEvent::SAVE_GAME, GlobalEvent::SETTINGS, GlobalEvent::EXIT},
        window_width, window_height) {
}

GameOver::GameOver(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, "Game over", std::vector{GlobalEvent::LOAD_GAME,
        GlobalEvent::EXIT, GlobalEvent::EXIT_APPLICATION},
        window_width, window_height) {
}

SettingsMenu::SettingsMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, "Settings", std::vector{GlobalEvent::EXIT}, window_width, window_height) {
}

RecordMenu::RecordMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, "Record menu", std::vector{GlobalEvent::EXIT}, window_width, window_height) {
}
