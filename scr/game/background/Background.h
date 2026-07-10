//
// Created by unrob on 10.07.2026.
//

#ifndef SPACE_ADVENTURE_BACKGROUND_H
#define SPACE_ADVENTURE_BACKGROUND_H

#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>

class Background {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture* background_texture = nullptr;
    SDL_FRect world_pos_central_plate = {0, 0, 2500, 2500};
    SDL_FPoint center_of_central_plate = {1250, -1250};

public:
    Background(SDL_Renderer *renderer);
    ~Background();

    void draw_background(float camera_x, float camera_y);
    void update(float delta_time, SDL_FRect player_pos);
};


#endif //SPACE_ADVENTURE_BACKGROUND_H