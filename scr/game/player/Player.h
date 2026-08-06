//
// Created by unrob on 08.07.2026.
//

#ifndef SPACE_ADVENTURE_PLAYER_H
#define SPACE_ADVENTURE_PLAYER_H

#include <iostream>
#include <vector>
#include <string>
#include "../GameEvent.h"
#include "../weapon/WeaponSystem.hpp"
#include "UpgradeDataManager.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include <map>
#include "UpgradesManager.h"

class Player {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture* player_texture = nullptr;

    SDL_FRect player_position = {0, 0, 160, 160};;
    double player_angle = 0.0;
    float player_health = 100;
    float player_speed = 1200;

    WeaponType current_weapon_type = WeaponType::Basic;
    EngineType current_engine_type = EngineType::Burst;
    ShieldType current_shield_type = ShieldType::Basic;
    float attack_interval;
    float attack_timer = 0.0f;

    bool is_attacking = false;
    bool is_moving = false;
    UpgradesManager upgrades_manager;

public:
    Player(SDL_Renderer *renderer);
    ~Player();

    void handle_event(SDL_Event *event);
    void update(float delta_time, std::vector<GameEvent> &events);
    void draw_player(float camera_x, float camera_y);

    SDL_FRect get_position() const;
    double get_player_angle() const;
    float get_texture_radius() const;
    float get_health() const { return player_health; }
    SDL_FPoint get_texture_center() const;
    WeaponType get_current_weapon() const;
    static bool is_weapon_unlocked(WeaponType weapon);

    void take_damage(float damage) { player_health -= damage; }
    static void unlocked_weapon(WeaponType weapon);
    void set_current_weapon(WeaponType new_weapon);

};


#endif //SPACE_ADVENTURE_PLAYER_H