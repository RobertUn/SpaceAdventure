//
// Created by unrob on 10.09.2026.
//

#include "RecordMenu.h"
#include "../interfaces/RecordInterface.hpp"
#include <format>

RecordMenu::RecordMenu(SDL_Renderer* renderer, int window_width, int window_height) :
    BaseMenu(renderer, ApplicationState::RECORD_MENU , std::vector{GlobalEventType::EXIT}, window_width, window_height) {
    for (size_t i = 0; i < records.size(); ++i) {
        SDL_Surface* text_surface;
        text_surface = TTF_RenderText_Blended(Fonts::get_classic(),
            std::format("{}", RecordInterface::get_instance().get_record(i)).c_str(), 0, textColor);
        if (!text_surface) {
            SDL_Log("Failed to create surface: %s", SDL_GetError());
            return;
        }
        records[i].texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);

        float text_w = 0, text_h = 0;
        SDL_GetTextureSize(records[i].texture, &text_w, &text_h);
        records[i].texture_position = {
            (window_width - text_w) / 2.0f,
            (window_height - text_h) / 8.0f + (i + 2) * padding,
            text_w,
            text_h
        };
    }
}

RecordMenu::~RecordMenu() {
    for (auto& record : records) {
        if (record.texture) SDL_DestroyTexture(record.texture);
    }
}

void RecordMenu::draw_menu() {
    BaseMenu::draw_menu();

    for (auto& record : records) {
        SDL_RenderTexture(renderer, record.texture, nullptr, &record.texture_position);
    }
}
