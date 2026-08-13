//
// Created by unrob on 12.08.2026.
//

#include "BaseMenu.h"
#include <string>

BaseMenu::BaseMenu(SDL_Renderer* renderer, int window_width, int window_height) : renderer(renderer),
        window_width(window_width), window_height(window_height) {

    std::string text = "Failed to create surface: %s";
    SDL_Surface* textSurface;
    textSurface = TTF_RenderText_Blended(Fonts::get_title(), text.c_str(), 0, textColor);
    if (!textSurface) {
        SDL_Log("Failed to create surface: %s", SDL_GetError());
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_DestroySurface(textSurface); // Освобождаем память поверхности после создания текстуры
    textSurface = nullptr;
}

void BaseMenu::draw_pause_menu() {
    // Включаем прозрачность для рендерера
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Рисуем полупрозрачный черный фон
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_FRect fill_rect = {0, 0, static_cast<float>(window_width), static_cast<float>(window_height)};
    SDL_RenderFillRect(renderer, &fill_rect);

    // Рисуем текст в его нормальном размере (например, в центре экрана)
    if (texture) {
        float text_w = 0, text_h = 0;
        SDL_GetTextureSize(texture, &text_w, &text_h);

        SDL_FRect text_rect = {
            (window_width - text_w) / 2.0f,
            (window_height - text_h) / 2.0f,
            text_w,
            text_h
        };

        SDL_RenderTexture(renderer, texture, nullptr, &text_rect);
    }
}