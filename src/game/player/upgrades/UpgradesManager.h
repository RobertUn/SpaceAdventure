//
// Created by unrob on 01.08.2026.
//

#ifndef SPACE_ADVENTURE_UPGRADESMANAGER_H
#define SPACE_ADVENTURE_UPGRADESMANAGER_H

#include "UpgradeDataManager.hpp"
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>
#include "../../weapon/WeaponSystem.hpp"

class UpgradesManager {
private:
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *weapon_texture = nullptr;
    SDL_Texture *engine_texture = nullptr;
    SDL_Texture *engine_effects_idle_texture = nullptr;
    SDL_Texture *engine_effects_powering_texture = nullptr;
    SDL_Texture *shield_texture = nullptr;

    WeaponType current_weapon_upgrade;
    EngineType current_engine_upgrade;
    ShieldType current_shield_upgrade;

    float weapon_frame_duration = 0.09f;
    float upgrade_frame_duration = 0.09f;
    float weapon_timer = 0.0f;
    float engine_timer = 0.0f;
    float shield_timer = 0.0f;
    int current_weapon_frame = 0;
    int current_engine_frame = 0;
    int current_shield_frame = 0;

    bool is_attack_animation = false;
    bool is_moving_animation = false;

    void draw_weapon(SDL_FRect player_screen_pos, double player_angle);
    void draw_engine(SDL_FRect player_screen_pos, double player_angle);
    void draw_shield(SDL_FRect player_screen_pos, double player_angle);

public:
    UpgradesManager(SDL_Renderer *renderer, WeaponType weapon_type,
        EngineType engine_type, ShieldType shield_type);
    ~UpgradesManager();

    void swap_weapon_upgrade(WeaponType new_weapon);
    void swap_engine_upgrade(EngineType new_engine);
    void swap_shield_upgrade(ShieldType new_shield);

    void rescale_bonus_attributes(PlayerBonusAttributes& player_attributes);

    void update(float delta_time, bool is_player_attacking, bool is_player_moving);
    void draw_upgrades(SDL_FRect player_screen_pos, double player_angle);
};


#endif //SPACE_ADVENTURE_UPGRADESMANAGER_H