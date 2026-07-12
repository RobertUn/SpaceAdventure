//
// Created by unrob on 11.07.2026.
//

#ifndef SPACE_ADVENTURE_SHOT_H
#define SPACE_ADVENTURE_SHOT_H
#include <SDL3/SDL_render.h>


class Shot {
protected:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* shot_texture = nullptr;
    SDL_FRect player_position;
    SDL_FRect shot_position;

    float speed = 2000.0f;
    double degrees;
    double velocity_x;
    double velocity_y;
    float life_time = 3.0f;
    bool is_shot_dead = false;

public:
    Shot(SDL_Renderer* renderer, SDL_FRect player_position, double degrees);
    ~Shot();

    void update(float delta_time);
    void draw_shot(float camera_x, float camera_y);
    bool is_dead() const;
};


#endif //SPACE_ADVENTURE_SHOT_H