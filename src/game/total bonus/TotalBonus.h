//
// Created by unrob on 24.08.2026.
//

#ifndef SPACE_ADVENTURE_TOTALBONUS_H
#define SPACE_ADVENTURE_TOTALBONUS_H

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>
#include "../../Fonts.hpp"
#include "../GameEvent.h"

class TotalBonus {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *text_texture = nullptr;
    int bonus_index = 0;
    SDL_FRect bonus_position{};
    SDL_Color base_color = {255, 255, 255, 255};
    SDL_Color selected_color = {97, 97, 97, 255};

    bool selected = false;

public:
    TotalBonus() = default;
    TotalBonus(SDL_Renderer *renderer, SDL_FRect position, int index);

    TotalBonus(const TotalBonus&) = delete;
    TotalBonus& operator=(const TotalBonus&) = delete;

    TotalBonus(TotalBonus&& other) noexcept;
    TotalBonus& operator=(TotalBonus&& other) noexcept;

    ~TotalBonus();

    void update();
    void handle_event(SDL_Event *application_event, std::vector<GameEvent>& event_queue);
    void draw_bonus();
};


#endif //SPACE_ADVENTURE_TOTALBONUS_H