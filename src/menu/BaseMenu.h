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
protected:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *title_texture = nullptr;
    ApplicationState state;
    int window_width;
    int window_height;
    std::vector<Button> buttons_menu;
    SDL_FRect title_positions;
    SDL_Color textColor = {255, 255, 255, 255};

public:
    BaseMenu(SDL_Renderer *renderer, ApplicationState state, std::vector<GlobalEventType> buttons, int window_width, int window_height);
    virtual ~BaseMenu();

    virtual void update();
    virtual void handle_event(SDL_Event *application_event, std::vector<GlobalEvent>& event_queue);
    virtual void draw_menu();

    ApplicationState get_state() const { return state; }
};


#endif //SPACE_ADVENTURE_PAUSEMENU_H