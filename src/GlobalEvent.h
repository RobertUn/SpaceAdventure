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
    GAMEPLAY,
    SETTINGS,
    RECORD_MENU
};

enum class GlobalEventType {
    START_NEW_GAME,
    SETTINGS,
    EXIT_GAME,
    EXIT_APPLICATION,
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
    ApplicationState new_application_state;
};

#endif //SPACE_ADVENTURE_GLOBALEVENT_H