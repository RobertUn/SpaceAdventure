//
// Created by unrob on 01.08.2026.
//

#include "UpgradesManager.h"

UpgradesManager::UpgradesManager(SDL_Renderer *renderer, WeaponType weapon_type,
        EngineType engine_type, ShieldType shield_type) : renderer(renderer),
            current_weapon_upgrade(weapon_type),
            current_engine_upgrade(engine_type),
            current_shield_upgrade(shield_type) {

    weapon_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->upgrade_file_path);
    engine_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, current_engine_upgrade)->upgrade_file_path);
    shield_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade)->upgrade_file_path);

    if (!weapon_texture || !engine_texture || !shield_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }
}

UpgradesManager::~UpgradesManager() {
    if (weapon_texture && engine_texture && shield_texture) {
        SDL_DestroyTexture(weapon_texture);
        SDL_DestroyTexture(engine_texture);
        SDL_DestroyTexture(shield_texture);
    }
}

void UpgradesManager::swap_weapon_upgrade(WeaponType new_weapon) {
    current_weapon_upgrade = new_weapon;
    weapon_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->upgrade_file_path);
}

void  UpgradesManager::update(float delta_time, bool is_player_attacking, bool is_player_moving) {
    if (is_player_attacking) { is_attack_animation = true; }
    if (is_player_moving) { is_moving_animation = true; }

    if (is_attack_animation) {
        weapon_timer += delta_time;
        if (weapon_timer >= frame_duration) {
            weapon_timer -= frame_duration;
            current_weapon_frame++;
            if (current_weapon_frame >=
                UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->total_frames) {
                current_weapon_frame = 0;
                is_attack_animation = false;
            }
        }
    }

    engine_timer += delta_time;
    if (engine_timer >= frame_duration) {
        engine_timer -= frame_duration;
        current_engine_frame++;
        if (current_engine_frame >=
            UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, current_engine_upgrade)->total_frames) {
            current_engine_frame = 0;
        }
    }

    shield_timer += delta_time;
    if (shield_timer >= frame_duration) {
        shield_timer -= frame_duration;
        current_shield_frame++;
        if (current_shield_frame >=
            UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade)->total_frames) {
            current_shield_frame = 0;
            }
    }
}

void UpgradesManager::draw_weapon(SDL_FRect screen_pos, double player_angle) {
    if (weapon_texture) {
        SDL_FRect sprite_rect;
        float size_frame = UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->size_frame;
        sprite_rect.x = current_weapon_frame * size_frame;
        sprite_rect.y = 0;
        sprite_rect.w = size_frame;
        sprite_rect.h = size_frame;

        SDL_RenderTextureRotated(renderer, weapon_texture, &sprite_rect, &screen_pos, player_angle, nullptr, SDL_FLIP_NONE);
    }
}
