//
// Created by unrob on 10.07.2026.
//

#include "Background.h"

Background::Background(SDL_Renderer *renderer) : renderer(renderer) {
    background_texture_1 = IMG_LoadTexture(renderer, "../assets/background/background1.png");
    background_texture_2 = IMG_LoadTexture(renderer, "../assets/background/background2.png");
    background_texture_3 = IMG_LoadTexture(renderer, "../assets/background/background3.png");
    background_texture_4 = IMG_LoadTexture(renderer, "../assets/background/background4.png");
    if (!background_texture_1 || !background_texture_2 || !background_texture_3 || !background_texture_4) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }
}

Background::~Background() {
    if (background_texture_1) SDL_DestroyTexture(background_texture_1);
    if (background_texture_2) SDL_DestroyTexture(background_texture_2);
    if (background_texture_3) SDL_DestroyTexture(background_texture_3);
    if (background_texture_4) SDL_DestroyTexture(background_texture_4);
}

void Background::draw_background(float camera_x, float camera_y) {
    std::array<SDL_Texture*, 4> textures = {
        background_texture_1,
        background_texture_2,
        background_texture_3,
        background_texture_4
    };

    for (size_t i = 0; i < 4; i++) {
        const float x = centers_layers[i].x;
        const float y = centers_layers[i].y;
        const float w  = centers_layers[i].w;
        const float h  = centers_layers[i].h;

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
            screen_pos.x -= camera_x * scroll_factor[i];
            screen_pos.y -= camera_y * scroll_factor[i];
            SDL_RenderTexture(renderer, textures[i], nullptr, &screen_pos);
        }
    }

}

void Background::update(const float camera_x, const float camera_y) {
    for (size_t i = 0; i < 4; i++) {
        SDL_FRect& center_layer = centers_layers[i];

        const float virtual_camera_x = camera_x * scroll_factor[i];
        const float virtual_camera_y = camera_y * scroll_factor[i];

        const float tile_center_x = center_layer.x + (center_layer.w / 2.0f);
        const float tile_center_y = center_layer.y + (center_layer.h / 2.0f);

        if (virtual_camera_x > tile_center_x) {
            center_layer.x += center_layer.w;
        }
        else if (virtual_camera_x < tile_center_x - center_layer.w) {
            center_layer.x -= center_layer.w;
        }

        if (virtual_camera_y > tile_center_y) {
            center_layer.y += center_layer.h;
        }
        else if (virtual_camera_y < tile_center_y - center_layer.h) {
            center_layer.y -= center_layer.h;
        }
    }
}