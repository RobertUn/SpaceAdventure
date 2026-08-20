//
// Created by unrob on 12.08.2026.
//

#ifndef SPACE_ADVENTURE_PAUSEMENU_H
#define SPACE_ADVENTURE_PAUSEMENU_H

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "../Fonts.hpp"
#include <array>
#include <vector>
#include "Button.h"
#include "../GlobalEvent.h"


class BaseMenu {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *texture = nullptr;
    int window_width;
    int window_height;
    SDL_FRect pause_menu_positions;
    SDL_Color textColor = {255, 255, 255, 255};

public:
    BaseMenu(SDL_Renderer *renderer, int window_width, int window_height);
    ~BaseMenu() = default;

    void update(float delta_time);
    void handle_event(SDL_Event *event) const;
    void draw_menu();
};


#endif //SPACE_ADVENTURE_PAUSEMENU_H