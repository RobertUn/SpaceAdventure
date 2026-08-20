//
// Created by unrob on 20.08.2026.
//

#ifndef SPACE_ADVENTURE_BUTTON_H
#define SPACE_ADVENTURE_BUTTON_H

#include <string>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "../Fonts.hpp"

class Button {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *text_texture = nullptr;
    SDL_FRect button_position{};
    SDL_Color base_color = {255, 255, 255, 255};
    SDL_Color selected_color = {97, 97, 97, 255};

    bool selected = false;

public:
    Button(SDL_Renderer *renderer, SDL_FRect button_position, const std::string& text);
    ~Button();

    void update();
    void handle_event(SDL_Event *event);
    void draw_button();
};


#endif //SPACE_ADVENTURE_BUTTON_H