//
// Created by unrob on 10.07.2026.
//

#include "Background.h"
#include <array>

Background::Background(SDL_Renderer *renderer) : renderer(renderer) {
    background_texture = IMG_LoadTexture(renderer, "../assets/background/background1.png");
    if (!background_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }
}

Background::~Background() {
    if (background_texture) {
        SDL_DestroyTexture(background_texture);
    }
}

void Background::draw_background(float camera_x, float camera_y) {
    const float x = world_pos_central_plate.x;
    const float y = world_pos_central_plate.y;
    const float w  = world_pos_central_plate.w;
    const float h  = world_pos_central_plate.h;

    std::array<SDL_FPoint, 9> plates = {
        // Верхний ряд
        SDL_FPoint{x - w, y - h}, // 0: Слева вверху
        SDL_FPoint{x,     y - h}, // 1: По центру вверху
        SDL_FPoint{x + w, y - h}, // 2: Справа вверху

        // Средний ряд
        SDL_FPoint{x - w, y},     // 3: Слева по центру
        SDL_FPoint{x,     y},     // 4: ЦЕНТРАЛЬНАЯ ПЛИТА
        SDL_FPoint{x + w, y},     // 5: Справа по центру

        // Нижний ряд
        SDL_FPoint{x - w, y + h}, // 6: Слева внизу
        SDL_FPoint{x,     y + h}, // 7: По центру внизу
        SDL_FPoint{x + w, y + h}  // 8: Справа внизу
    };

    for (const auto [px, py] : plates) {
        SDL_FRect screen_pos = {px, py, w, h};
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;
        SDL_RenderTexture(renderer, background_texture, nullptr, &screen_pos);
    }
}

void Background::update(float delta_time, const SDL_FRect player_pos) {
    const float player_center_x = player_pos.x + (player_pos.w / 2.0f);
    const float player_center_y = player_pos.y + (player_pos.h / 2.0f);

    if (player_center_x > world_pos_central_plate.x + world_pos_central_plate.w) {
        world_pos_central_plate.x += world_pos_central_plate.w;
    }
    else if (player_center_x < world_pos_central_plate.x) {
        world_pos_central_plate.x -= world_pos_central_plate.w;
    }

    if (player_center_y > world_pos_central_plate.y + world_pos_central_plate.h) {
        world_pos_central_plate.y += world_pos_central_plate.h;
    }
    else if (player_center_y < world_pos_central_plate.y) {
        world_pos_central_plate.y -= world_pos_central_plate.h;
    }
}