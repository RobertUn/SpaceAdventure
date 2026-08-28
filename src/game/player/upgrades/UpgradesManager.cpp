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
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->upgrade_file_path.c_str());
    engine_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, current_engine_upgrade)->upgrade_file_path.c_str());
    engine_effects_idle_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_engine_effects_info(current_engine_upgrade).idle_file_path.c_str());
    engine_effects_powering_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_engine_effects_info(current_engine_upgrade).powering_file_path.c_str());
    shield_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade)->upgrade_file_path.c_str());

    if (!weapon_texture || !engine_texture || !engine_effects_idle_texture
        || !engine_effects_powering_texture || !shield_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    weapon_frame_duration = (WeaponSystem::get_instance().get_interval_by_name(current_weapon_upgrade) /
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->total_frames);
}

UpgradesManager::~UpgradesManager() {
    SDL_DestroyTexture(weapon_texture);
    SDL_DestroyTexture(engine_texture);
    SDL_DestroyTexture(engine_effects_idle_texture);
    SDL_DestroyTexture(engine_effects_powering_texture);
    SDL_DestroyTexture(shield_texture);

}

void UpgradesManager::draw_weapon(SDL_FRect player_screen_pos, double player_angle) {
    if (weapon_texture) {
        SDL_FRect sprite_rect;
        const float size_frame = UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->size_frame;
        sprite_rect.x = static_cast<float>(current_weapon_frame) * size_frame;
        sprite_rect.y = 0;
        sprite_rect.w = size_frame;
        sprite_rect.h = size_frame;

        SDL_RenderTextureRotated(renderer, weapon_texture, &sprite_rect, &player_screen_pos, player_angle, nullptr, SDL_FLIP_NONE);
    }
}

void UpgradesManager::draw_engine(SDL_FRect player_screen_pos, double player_angle) {
    if (engine_texture && engine_effects_idle_texture) {
        //engine
        SDL_RenderTextureRotated(renderer, engine_texture, nullptr, &player_screen_pos, player_angle, nullptr, SDL_FLIP_NONE);

        //engine effect
        SDL_FRect sprite_rect;
        EngineEffects effects = UpgradeDataManager::get_instance().get_engine_effects_info(current_engine_upgrade);
        float size_frame = is_moving_animation ? effects.size_powering_frame : effects.size_idle_frame;

        sprite_rect.x = static_cast<float>(current_engine_frame) * size_frame;
        sprite_rect.y = 0;
        sprite_rect.w = size_frame;
        sprite_rect.h = size_frame;

        SDL_RenderTextureRotated(renderer, is_moving_animation ? engine_effects_powering_texture : engine_effects_idle_texture,
            &sprite_rect, &player_screen_pos, player_angle, nullptr, SDL_FLIP_NONE);
    }
}

void UpgradesManager::draw_shield(SDL_FRect player_screen_pos, double player_angle) {
    if (shield_texture) {
        SDL_FRect sprite_rect;
        const float size_frame = UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade)->size_frame;
        const float shield_offset = 8.0f;
        sprite_rect.x = static_cast<float>(current_shield_frame) * size_frame;
        sprite_rect.y = 0;
        sprite_rect.w = size_frame;
        sprite_rect.h = size_frame;

        //  4 - глобальный коэффицент всех текстур для игрока(его самого, оружия двигателей)
        player_screen_pos.x -= shield_offset * 4;
        player_screen_pos.y -= shield_offset * 4;
        player_screen_pos.w = size_frame * 4;
        player_screen_pos.h = size_frame * 4;

        SDL_RenderTextureRotated(renderer, shield_texture, &sprite_rect, &player_screen_pos, player_angle, nullptr, SDL_FLIP_NONE);
    }
}

void UpgradesManager::swap_weapon_upgrade(WeaponType new_weapon) {
    SDL_DestroyTexture(weapon_texture);
    current_weapon_upgrade = new_weapon;
    weapon_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->upgrade_file_path.c_str());
    weapon_frame_duration = (WeaponSystem::get_instance().get_interval_by_name(current_weapon_upgrade) /
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->total_frames);
}

void UpgradesManager::swap_engine_upgrade(EngineType new_engine) {
    SDL_DestroyTexture(engine_texture);
    SDL_DestroyTexture(engine_effects_idle_texture);
    SDL_DestroyTexture(engine_effects_powering_texture);
    current_engine_upgrade = new_engine;
    engine_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, current_engine_upgrade)->upgrade_file_path.c_str());
    engine_effects_idle_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_engine_effects_info(current_engine_upgrade).idle_file_path.c_str());
    engine_effects_powering_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_engine_effects_info(current_engine_upgrade).powering_file_path.c_str());
}

void UpgradesManager::swap_shield_upgrade(ShieldType new_shield) {
    SDL_DestroyTexture(shield_texture);
    current_shield_upgrade = new_shield;
    shield_texture = IMG_LoadTexture(renderer,
        UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade)->upgrade_file_path.c_str());
}

void  UpgradesManager::update(float delta_time, bool is_player_attacking, bool is_player_moving) {
    if (is_player_attacking) { is_attack_animation = true; }
    if (is_attack_animation) {
        weapon_timer += delta_time;
        if (weapon_timer >= weapon_frame_duration) {
            weapon_timer -= weapon_frame_duration;
            current_weapon_frame++;
            if (current_weapon_frame >=
                UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, current_weapon_upgrade)->total_frames) {
                current_weapon_frame = 0;
                is_attack_animation = false;
            }
        }
    }

    if (is_player_moving != is_moving_animation) {
        current_engine_frame = 0;
        engine_timer = 0.0f;
        is_moving_animation = is_player_moving;
    }

    engine_timer += delta_time;
    if (engine_timer >= upgrade_frame_duration) {
        engine_timer -= upgrade_frame_duration;
        current_engine_frame++;
        EngineEffects effects = UpgradeDataManager::get_instance().get_engine_effects_info(current_engine_upgrade);

        int max_frames = is_moving_animation ? effects.powering_total_frames : effects.idle_total_frames;
        if (current_engine_frame >= max_frames) {
            current_engine_frame = 0;
        }
    }

    shield_timer += delta_time;
    if (shield_timer >= upgrade_frame_duration) {
        shield_timer -= upgrade_frame_duration;
        current_shield_frame++;
        if (current_shield_frame >=
            UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade)->total_frames) {
            current_shield_frame = 0;
        }
    }
}

void UpgradesManager::rescale_bonus_attributes(PlayerBonusAttributes &player_attributes) {
    player_attributes.set_to_base();

    const auto* engine_bonus = UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, current_engine_upgrade);
    player_attributes.speed_bonus += engine_bonus->speed_bonus;
    player_attributes.damage_bonus += engine_bonus->damage_bonus;
    player_attributes.health_shield_bonus += engine_bonus->health_shield_bonus;
    player_attributes.attack_interval_bonus += engine_bonus->fire_rate_bonus;
    player_attributes.damage_reduce_bonus += engine_bonus->damage_reduce_bonus;
    player_attributes.score_bonus += engine_bonus->score_bonus;
    player_attributes.health_bonus += engine_bonus->health_bonus;

    const auto* shield_bonus = UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, current_shield_upgrade);
    player_attributes.speed_bonus += shield_bonus->speed_bonus;
    player_attributes.damage_bonus += shield_bonus->damage_bonus;
    player_attributes.health_shield_bonus += shield_bonus->health_shield_bonus;
    player_attributes.attack_interval_bonus += shield_bonus->fire_rate_bonus;
    player_attributes.damage_reduce_bonus += shield_bonus->damage_reduce_bonus;
    player_attributes.score_bonus += shield_bonus->score_bonus;
    player_attributes.health_bonus += shield_bonus->health_bonus;
}

void UpgradesManager::draw_upgrades(SDL_FRect player_screen_pos, double player_angle) {
    draw_engine(player_screen_pos, player_angle);
    draw_weapon(player_screen_pos, player_angle);
    draw_shield(player_screen_pos, player_angle);
}