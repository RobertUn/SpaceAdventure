//
// Created by unrob on 20.08.2026.
//

#include "Button.h"

Button::Button(SDL_Renderer* renderer, SDL_FRect button_position, const std::string& text) :
            renderer(renderer), button_position(button_position) {
    SDL_Surface* text_surface = TTF_RenderText_Blended(Fonts::get_classic(), text.c_str(), 0, base_color);
    if (!text_surface) {
        SDL_Log("Failed to create surface: %s", SDL_GetError());
        return;
    }

    text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);
    text_surface = nullptr;
}

Button::~Button() {
    SDL_DestroyTexture(text_texture);
}

void Button::update() {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };

    if (SDL_PointInRectFloat(&mouse_point, &button_position)) {
        selected = true;
    }
    else {
        selected = false;
    }
}

void Button::handle_event(SDL_Event* event) {
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event->button.button == SDL_BUTTON_LEFT && selected) {
            std::cout << "1" << std::endl;
        }
    }
}

void Button::draw_button() {
    if (selected) {
        SDL_SetTextureColorMod(text_texture, selected_color.r, selected_color.g, selected_color.b);
    }
    SDL_RenderTexture(renderer, text_texture, nullptr, &button_position);
    SDL_SetTextureColorMod(text_texture, base_color.r, base_color.g, base_color.b);
}
