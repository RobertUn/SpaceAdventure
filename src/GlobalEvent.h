//
// Created by unrob on 12.08.2026.
//

#ifndef SPACE_ADVENTURE_GLOBALEVENT_H
#define SPACE_ADVENTURE_GLOBALEVENT_H

#include <array>
#include <string>
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>


enum class ApplicationState {
    MAIN_MENU,
    PAUSE_MENU,
    GAME_OVER,
    SETTINGS,
    RECORD_MENU,
    GAMEPLAY
};

inline const std::array<std::string, 5> TitleString = {
    "Main menu", "Pause menu", "Game over",
    "Settings", "Record menu"
};

enum class GlobalEventType {
    START_NEW_GAME,
    SETTINGS,
    EXIT,
    EXIT_APPLICATION,
    CONTINUE_THIS_GAME,
    SAVE_GAME,
    LOAD_GAME,
    RECORD_MENU,
    PAUSE_MENU,
    GAME_OVER,
    CHANGE_VALUE_VOLUME
};

struct GlobalEvent {
    GlobalEventType event_type;
    float float_data{};
    double double_data{};
};

inline const std::array<std::string, 10> ButtonString = {
    "New game", "Settings", "Exit", "Exit application", "Continue",
    "Save game","Load game", "Record menu", "Pause", "End game"
};

#endif //SPACE_ADVENTURE_GLOBALEVENT_H