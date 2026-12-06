//
// Created by unrob on 14.07.2026.
//

#ifndef SPACE_ADVENTURE_ENEMY_H
#define SPACE_ADVENTURE_ENEMY_H

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <vector>
#include "../GameEvent.h"
#include "../weapon/WeaponSystem.hpp"

class Enemy {
private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* enemy_texture = nullptr;
    const float spawn_dist = 1500.0f;

    SDL_FRect enemy_position;
    double enemy_angle = 0.0;
    float enemy_texture_width;
    float enemy_texture_height;
    float total_frame;

    float speed;
    double score;
    float health;

    WeaponType enemy_weapon_type;
    float attack_timer = 0.0f;
    float attack_interval = 1.0f;
    bool is_enemy_dead = false;

    std::vector<GameEvent>* event_queue = nullptr;

public:
    Enemy(SDL_Renderer* renderer, const SDL_FRect& player_position,
        std::vector<GameEvent>* event_queue,
        WeaponType weapon_type, std::string file_path,
        float width, float height, float total_frame,
        float speed, float health, double score);
    virtual ~Enemy();

    void update(float delta_time, SDL_FRect player_position);
    void draw_enemy(float camera_x, float camera_y);
    void shoot();

    SDL_FRect get_position() const { return enemy_position; }
    double get_angle() const { return enemy_angle; }
    float get_texture_radius() const { return ((enemy_position.h + enemy_position.w) / 4.0f) * 0.7f; }
    SDL_FPoint get_texture_center() const { return SDL_FPoint{ enemy_position.x + (enemy_position.w / 2.0f), enemy_position.y + (enemy_position.h / 2.0f) }; }

    WeaponType get_weapon_type() const { return enemy_weapon_type; }

    void take_damage(float damage) { health -= damage; }
    float get_health() const { return health; };
    float get_score() const { return score; };
    bool is_dead() const { return is_enemy_dead; }
    void destroy() { is_enemy_dead = true; }
};


#endif //SPACE_ADVENTURE_ENEMY_H