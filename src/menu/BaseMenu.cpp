//
// Created by unrob on 12.08.2026.
//

#include "BaseMenu.h"
#include <string>

BaseMenu::BaseMenu(SDL_Renderer *renderer, ApplicationState state, std::vector<GlobalEventType> buttons, int window_width, int window_height) :
        renderer(renderer), state(state), window_width(window_width), window_height(window_height) {

    SDL_Surface* text_surface;
    text_surface = TTF_RenderText_Blended(Fonts::get_title(), TitleString[static_cast<int>(state)].c_str(), 0, textColor);
    if (!text_surface) {
        SDL_Log("Failed to create surface: %s", SDL_GetError());
        return;
    }

    title_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);

    float text_w = 0, text_h = 0;
    SDL_GetTextureSize(title_texture, &text_w, &text_h);
    title_positions = {
        (window_width - text_w) / 2.0f,
        (window_height - text_h) / 8.0f,
        text_w,
        text_h
    };

    buttons_menu.reserve(buttons.size());
    for (size_t i = 0; i < buttons.size(); i++) {
        SDL_FRect button_positions = title_positions;
        button_positions.x = (window_width / 2.0f);
        button_positions.y += 80.0f * (i + 1);
        buttons_menu.emplace_back(renderer, button_positions, buttons[i]);
    }
}

BaseMenu::~BaseMenu() {
    if (title_texture) SDL_DestroyTexture(title_texture);
}

void BaseMenu::update() {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };
    for (auto& button : buttons_menu) {
        button.update(mouse_point);
    }
}

void BaseMenu::handle_event(SDL_Event* application_event, std::vector<GlobalEvent>& event_queue) {
    for (auto& button : buttons_menu) {
        button.handle_event(application_event, event_queue);
    }
}

void BaseMenu::draw_menu() {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_FRect fill_rect = {0, 0, static_cast<float>(window_width), static_cast<float>(window_height)};
    SDL_RenderFillRect(renderer, &fill_rect);

    if (title_texture) {
        SDL_RenderTexture(renderer, title_texture, nullptr, &title_positions);
    }

    for (auto& button : buttons_menu) {
        button.draw_button();
    }
}