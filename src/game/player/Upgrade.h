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

    UpgradeType upgrade_type;
    SubtypeVariant upgrade_subtype;
    const float spawn_dist = 150.0f;
    SDL_FRect upgrade_position;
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

    void unlock();
    bool is_dead() { return is_upgrade_dead; };
};


#endif //SPACE_ADVENTURE_UPGRADESSPAWNER_H