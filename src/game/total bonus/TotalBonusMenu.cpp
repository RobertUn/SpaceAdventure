//
// Created by unrob on 24.08.2026.
//

#include "TotalBonusMenu.h"
#include <random>

TotalBonusMenu::TotalBonusMenu(SDL_Renderer *renderer, int window_width, int window_height) :
                renderer(renderer), window_width(window_width), window_height(window_height) {
    SDL_Surface *text_surface;
    text_surface = TTF_RenderText_Blended(Fonts::get_title(), "Change total bonus", 0, text_color);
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

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> type_dist(0, 6);
    for (size_t i = 0; i < bonus_menu.size(); i++) {
        SDL_FRect bonus_positions = title_positions;
        bonus_positions.x = (window_width / 2.0f);
        bonus_positions.y += 80.0f * (i + 1);
        bonus_menu[i] = TotalBonus(renderer, bonus_positions, type_dist(gen));
    }
}

TotalBonusMenu::~TotalBonusMenu() {
    SDL_DestroyTexture(title_texture);
}

void TotalBonusMenu::update() {
    for (auto& bonus : bonus_menu) {
        bonus.update();
    }
}

void TotalBonusMenu::handle_event(SDL_Event *application_event, std::vector<GameEvent>& event_queue) {
    for (auto& bonus : bonus_menu) {
        bonus.handle_event(application_event, event_queue);
    }
}

void TotalBonusMenu::draw_bonus_menu() {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_FRect fill_rect = {0, 0, static_cast<float>(window_width), static_cast<float>(window_height)};
    SDL_RenderFillRect(renderer, &fill_rect);

    if (title_texture) {
        SDL_RenderTexture(renderer, title_texture, nullptr, &title_positions);
    }

    for (auto& bonus : bonus_menu) {
        bonus.draw_bonus();
    }
}
