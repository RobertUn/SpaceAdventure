//
// Created by unrob on 23.08.2026.
//

#ifndef SPACE_ADVENTURE_MENUS_H
#define SPACE_ADVENTURE_MENUS_H

#include "BaseMenu.h"

class MainMenu : public BaseMenu {
public:
    MainMenu(SDL_Renderer* renderer, int window_width, int window_height);
};

class PauseMenu : public BaseMenu {
public:
    PauseMenu(SDL_Renderer* renderer, int window_width, int window_height);
};

class GameOver : public BaseMenu {
public:
    GameOver(SDL_Renderer* renderer, int window_width, int window_height);
};

class SettingsMenu : public BaseMenu {
public:
    SettingsMenu(SDL_Renderer* renderer, int window_width, int window_height);
};

class RecordMenu : public BaseMenu {
public:
    RecordMenu(SDL_Renderer* renderer, int window_width, int window_height);
};

class EndGame : public BaseMenu {
public:
    EndGame(SDL_Renderer* renderer, int window_width, int window_height);
};


#endif //SPACE_ADVENTURE_MENUS_H