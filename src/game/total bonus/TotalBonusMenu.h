//
// Created by unrob on 24.08.2026.
//

#ifndef SPACE_ADVENTURE_TOTALBONUSMENU_H
#define SPACE_ADVENTURE_TOTALBONUSMENU_H

#include <array>
#include "../GameAttributes.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "TotalBonus.h"

class TotalBonusMenu {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *title_texture = nullptr;
    int window_width;
    int window_height;
    std::array<TotalBonus, 3> bonus_menu{};
    SDL_FRect title_positions;
    SDL_Color text_color = {255, 255, 255, 255};

public:
    TotalBonusMenu(SDL_Renderer *renderer, int window_width, int window_height);
    ~TotalBonusMenu();

    void update();
    void handle_event(SDL_Event *application_event, std::vector<GameEvent>& event_queue);
    void draw_bonus_menu();
};


#endif //SPACE_ADVENTURE_TOTALBONUSMENU_H