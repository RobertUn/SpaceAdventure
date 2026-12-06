//
// Created by unrob on 08.08.2026.
//

#ifndef SPACE_ADVENTURE_UPGRADESSPAWNER_H
#define SPACE_ADVENTURE_UPGRADESSPAWNER_H

#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <type_traits>
#include <iostream>
#include <random>
#include <cmath>
#include <variant>
#include "UpgradeDataManager.hpp"

class Upgrade {
private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* shell_texture = nullptr;
    SDL_Texture* icon_texture = nullptr;

    SDL_FRect upgrade_position;
    SDL_FRect shell_sprite_rect = {0, 0, 64, 64};
    SDL_FRect icon_sprite_rect = {0, 0, 0, 0};

    float frame_duration = 0.09f;
    float upgrade_timer = 0.0f;
    int current_upgrade_frame = 0;

    UpgradeType upgrade_type;
    SubtypeVariant upgrade_subtype;
    const float spawn_dist = 1500.0f;
    float life_time = 120.0f;
    bool is_upgrade_dead = false;

public:
    Upgrade(SDL_Renderer* renderer, const SDL_FRect& player_position, UpgradeType type, SubtypeVariant subtype);
    // Запрещаем копирование
    Upgrade(const Upgrade&) = delete;
    Upgrade& operator=(const Upgrade&) = delete;

    // Разрешаем перемещение
    Upgrade(Upgrade&& other) noexcept;
    Upgrade& operator=(Upgrade&& other) noexcept;

    ~Upgrade();

    void update(float delta_time);
    void draw_upgrade(float camera_x, float camera_y);

    SDL_FRect get_position() const { return upgrade_position; }
    float get_texture_radius() const { return ((upgrade_position.h + upgrade_position.w) / 4.0f) * 0.7f; }
    SDL_FPoint get_texture_center() const { return SDL_FPoint{ upgrade_position.x + (upgrade_position.w / 2.0f), upgrade_position.y + (upgrade_position.h / 2.0f) }; }

    void unlock();
    bool is_dead() const { return is_upgrade_dead; };
    void destroy() { is_upgrade_dead = true; };
};


#endif //SPACE_ADVENTURE_UPGRADESSPAWNER_H