//
// Created by unrob on 11.07.2026.
//

#include <iostream>
#include <cmath>
#include "Shot.h"
#include <SDL3_image/SDL_image.h>

Shot::Shot(SDL_Renderer *renderer, SDL_FRect player_position, double degrees) : renderer(renderer), player_position(player_position), degrees(degrees) {
    shot_texture = IMG_LoadTexture(renderer, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Auto cannon bullet.png");
    if (!shot_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    shot_position = {player_position.x + (player_position.w / 2), player_position.y, 32, 32};
    degrees -= 90.0f;
    double radians = degrees * (M_PI / 180.0f);
    velocity_x = cos(radians) * speed;
    velocity_y = sin(radians) * speed;
}

Shot::~Shot() {
    if (shot_texture) {
        SDL_DestroyTexture(shot_texture);
    }
}

void Shot::update(float delta_time) {
    shot_position.x += velocity_x * delta_time;
    shot_position.y += velocity_y * delta_time;

    life_time -= delta_time;
    if (life_time <= 0.0f) {
        is_shot_dead = true;
    }
}

void Shot::draw_shot(float camera_x, float camera_y) {
    if (shot_texture) {
        SDL_FRect screen_pos = shot_position;
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;

        SDL_RenderTexture(renderer, shot_texture, nullptr, &screen_pos);
    }
}

bool Shot::is_dead() const  {
    return is_shot_dead;
}
