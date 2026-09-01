//
// Created by unrob on 08.07.2026.
//

#ifndef SPACE_ADVENTURE_PLAYER_H
#define SPACE_ADVENTURE_PLAYER_H

#include <iostream>
#include <string>
#include "../GameEvent.h"
#include "../weapon/WeaponSystem.hpp"
#include "upgrades/UpgradeDataManager.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <map>
#include <vector>
#include <ranges>
#include <array>
#include "upgrades/UpgradesManager.h"
#include "Healer.h"

class Player {
private:
    SDL_Renderer *renderer = nullptr;
    size_t current_player_texture_index = 0;
    std::array<SDL_Texture*, 4> player_textures{};

    SDL_FRect player_position = {0, 0, 192, 192};;
    double player_angle = 0.0;

    WeaponType current_weapon_type = WeaponType::None;
    EngineType current_engine_type = EngineType::None;
    ShieldType current_shield_type = ShieldType::None;
    float attack_timer = 0.0f;

    bool is_attacking = false;
    bool is_moving = false;
    UpgradesManager upgrades_manager;

    PlayerCurrentAttributes player_current_attributes;
    PlayerBonusAttributes player_bonus_attributes;

public:
    Player(SDL_Renderer *renderer);
    ~Player();

    void handle_event(SDL_Event *event);
    void update(float delta_time, std::vector<GameEvent> &events);
    void draw_player(float camera_x, float camera_y);

    SDL_FRect get_position() const;
    SDL_Texture* get_texture() const;
    double get_player_angle() const;
    float get_texture_radius() const;
    SDL_FPoint get_texture_center() const;

    WeaponType get_current_weapon() const;
    EngineType get_current_engine_type() const;
    ShieldType get_current_shield() const;
    PlayerCurrentAttributes get_player_attributes() const;

    void take_damage(float damage);
    void take_health(HealerType);
    void set_current_weapon(WeaponType new_weapon);
    void set_current_engine(EngineType new_engine);
    void set_current_shield(ShieldType new_shield);

};


#endif //SPACE_ADVENTURE_PLAYER_H