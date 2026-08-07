//
// Created by unrob on 10.07.2026.
//

#ifndef SPACE_ADVENTURE_BACKGROUND_H
#define SPACE_ADVENTURE_BACKGROUND_H

#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <array>

class Background {
private:
    SDL_Renderer *renderer = nullptr;

    SDL_Texture* background_texture_1 = nullptr;
    SDL_Texture* background_texture_2 = nullptr;
    SDL_Texture* background_texture_3 = nullptr;
    SDL_Texture* background_texture_4 = nullptr;

    std::array<SDL_FRect, 4> centers_layers = {
        SDL_FRect{0, 0, 2500, 2500},
        SDL_FRect{0, 0, 2500, 2500},
        SDL_FRect{0, 0, 2500, 2500},
        SDL_FRect{0, 0, 2500, 2500}
    };

    std::array<float, 4> scroll_factor = {0.1f, 0.4f, 0.7f, 0.9f};

public:
    Background(SDL_Renderer *renderer);
    ~Background();

    void draw_background(float camera_x, float camera_y);
    void update(float camera_x, float camera_y);
};


#endif //SPACE_ADVENTURE_BACKGROUND_H