//
// Created by unrob on 14.07.2026.
//

#ifndef SPACE_ADVENTURE_ENEMY_H
#define SPACE_ADVENTURE_ENEMY_H

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <string>

class Enemy {
private:
    SDL_Renderer* renderer;
    SDL_Texture* enemy_texture = nullptr;

    SDL_FRect enemy_position;
    double enemy_angle;
    float enemy_texture_width;
    float enemy_texture_height;
    float spawn_dist = 150.0f;
    float speed;
    std::string enemy_weapon_type;
    float total_frame;

    void init_enemy(const SDL_FRect& player_position, const char* file_path);

public:
    Enemy(SDL_Renderer* renderer, const SDL_FRect& player_position, std::string enemy_weapon_type,
        const char* file_path, float width, float height, float total_frame, float speed);
    virtual ~Enemy();

    void update(float delta_time, SDL_FRect player_position);
    void draw_enemy(float camera_x, float camera_y);

    SDL_FRect get_position() const { return  enemy_position; }
};


#endif //SPACE_ADVENTURE_ENEMY_H