//
// Created by unrob on 12.08.2026.
//

#ifndef SPACE_ADVENTURE_GLOBALEVENT_H
#define SPACE_ADVENTURE_GLOBALEVENT_H

#include <array>
#include <string>
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>

enum class GameState {
    MAIN_MENU,
    SETTINGS_MENU,
    PAUSE_MENU,
    GAMEPLAY,
    GAME_OVER
};

enum class GlobalEventType {
    START_NEW_GAME,
    SETTINGS,
    EXIT,
    CONTINUE_THIS_GAME,
    SAVE_GAME,
    LOAD_GAME,
    MAIN_MENU
};

//должен хранить TTF_RenderText_Blended*
inline std::array<std::string, 7> ButtonType = {
    "New game", "Settings", "Exit", "Continue",
    "Save game","Load game", "Main menu"
};

struct GlobalEvent {
    GlobalEventType event_type;
    GameState new_game_state;
};

#endif //SPACE_ADVENTURE_GLOBALEVENT_H