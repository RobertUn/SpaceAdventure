//
// Created by unrob on 24.08.2026.
//

#include "TotalBonus.h"

#include "TotalBonusSystem.hpp"



TotalBonus::TotalBonus(SDL_Renderer *renderer, SDL_FRect position, int index) :
                renderer(renderer), bonus_position(position), bonus_index(index) {
    SDL_Surface* text_surface = TTF_RenderText_Blended(Fonts::get_classic(),
        TotalBonusSystem::get_instance().get_total_bonus(bonus_index).text.c_str(),
        0, base_color);

    text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);

    float text_w = 0, text_h = 0;
    SDL_GetTextureSize(text_texture, &text_w, &text_h);
    bonus_position.x -= text_w / 2.0f;
    bonus_position.w = text_w;
    bonus_position.h = text_h;
}

TotalBonus::TotalBonus(TotalBonus &&other) noexcept :
    renderer(other.renderer),
    text_texture(other.text_texture),
    bonus_position(other.bonus_position),
    bonus_index(other.bonus_index),
    base_color(other.base_color),
    selected_color(other.selected_color),
    selected(other.selected) {
    other.text_texture = nullptr;
}

TotalBonus& TotalBonus::operator=(TotalBonus&& other) noexcept {
    if (this != &other) {
        SDL_DestroyTexture(text_texture);
        renderer = other.renderer;
        text_texture = other.text_texture;
        bonus_position = other.bonus_position;
        bonus_index = other.bonus_index;
        base_color = other.base_color;
        selected_color = other.selected_color;
        selected = other.selected;
        other.text_texture = nullptr;
    }
    return *this;
}

TotalBonus::~TotalBonus() {
    SDL_DestroyTexture(text_texture);
}

void TotalBonus::update() {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };

    if (SDL_PointInRectFloat(&mouse_point, &bonus_position)) {
        selected = true;
    }
    else {
        selected = false;
    }
}

void TotalBonus::handle_event(SDL_Event *application_event, std::vector<GameEvent>& event_queue) {
    if (application_event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (application_event->button.button == SDL_BUTTON_LEFT && selected) {
            TotalBonusSystem::get_instance().get_total_bonus(bonus_index).apply_total_bonus();
            GameEvent changed_event;
            changed_event.event_type = GameEventType::TOTAL_BONUS_CHANGED;
            event_queue.push_back(changed_event);
        }
    }
}

void TotalBonus::draw_bonus() {
    if (!text_texture) return;

    SDL_Color current_color = selected ? selected_color : base_color;
    SDL_SetTextureColorMod(text_texture, current_color.r, current_color.g, current_color.b);
    SDL_RenderTexture(renderer, text_texture, nullptr, &bonus_position);
}
