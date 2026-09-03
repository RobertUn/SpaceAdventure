//
// Created by unrob on 26.08.2026.
//

#include <cmath>
#include "Inventory.h"
#include <algorithm>
#include <format>
#include <SDL3_ttf/SDL_ttf.h>

Inventory::Inventory(SDL_Renderer *renderer, int window_width, int window_height,
    const PlayerCurrentAttributes& player_attributes, WeaponType current_weapon) :
                renderer(renderer), window_width(window_width), window_height(window_height) {
    unlock_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/base_icon.png");
    lock_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/lock_icon.png");
    current_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/current_icon.png");
    selected_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/inventory/selected_icon.png");
    player_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/InfoBar/shell_idle.png");

    calculate_positions(weapon_icon_texture, std::array<float, 4>{ 225.0f, 255.0f, 285.0f, 315.0f });
    calculate_positions(engine_icon_texture, std::array<float, 4>{ 120.0f, 145.0f, 170.0f, 195.0f });
    calculate_positions(shield_icon_texture, std::array<float, 4>{ -15.0f, 10.0f, 35.0f, 60.0f });

    player_position = {
        (window_width / 2.0f) - (player_size / 2.0f), (window_height / 2.0f) - (player_size / 2.0f), player_size, player_size
    };
    source_stat_position.x = (static_cast<float>(window_width) / 40);
    source_stat_position.y = (static_cast<float>(window_height) / 40);

    rescale_statistic(player_attributes, current_weapon);
}

Inventory::~Inventory() {
    SDL_DestroyTexture(unlock_shell_texture);
    SDL_DestroyTexture(lock_shell_texture);
    SDL_DestroyTexture(current_shell_texture);
    SDL_DestroyTexture(selected_shell_texture);
    SDL_DestroyTexture(player_shell_texture);
    for (auto& texture : weapon_icon_texture) {
        SDL_DestroyTexture(texture.texture);
    }
    for (auto& texture : engine_icon_texture) {
        SDL_DestroyTexture(texture.texture);
    }
    for (auto& texture : shield_icon_texture) {
        SDL_DestroyTexture(texture.texture);
    }
    for (auto& texture : player_statistic) {
        SDL_DestroyTexture(texture.texture);
    }
}

void Inventory::set_stat_info(std::string text, StatTexture& stat, SDL_FRect pos) {
    if (stat.texture) SDL_DestroyTexture(stat.texture);

    SDL_Surface *surface = TTF_RenderText_Solid(Fonts::get_little(), text.c_str(), 0, {255, 255, 255, 255});
    stat.texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    surface = nullptr;
    float text_w = 0, text_h = 0;
    SDL_GetTextureSize(stat.texture, &text_w, &text_h);

    stat.position.x = pos.x;
    stat.position.y = pos.y;
    stat.position.w = text_w;
    stat.position.h = text_h;
}

void Inventory::rescale_statistic(const PlayerCurrentAttributes& player_attributes, WeaponType current_weapon) {
    set_stat_info(std::format("Health: {} / {}", player_attributes.current_health, player_attributes.max_health),
        player_statistic[0], {source_stat_position.x, source_stat_position.y + (stat_padding * 0), 0, 0});
    set_stat_info(std::format("Shield: {} / {}", player_attributes.current_health_shield, player_attributes.max_health_shield),
        player_statistic[1], {source_stat_position.x, source_stat_position.y + (stat_padding * 1), 0, 0});
    set_stat_info(std::format("Damage reduce: {}", (player_attributes.damage_reduce_coefficient)),
        player_statistic[2], {source_stat_position.x, source_stat_position.y + (stat_padding * 2), 0, 0});
    set_stat_info(std::format("Damage: {}", (shot_damage[std::max((static_cast<int>(current_weapon) - 1), 0)] * player_attributes.damage_coefficient)),
        player_statistic[3], {source_stat_position.x, source_stat_position.y + (stat_padding * 3), 0, 0});
    set_stat_info(std::format("Attack interval: {}", player_attributes.attack_interval),
        player_statistic[4], {source_stat_position.x, source_stat_position.y + (stat_padding * 4), 0, 0});
    set_stat_info(std::format("Speed: {}", player_attributes.speed),
        player_statistic[5], {source_stat_position.x, source_stat_position.y + (stat_padding * 5), 0, 0});
    set_stat_info(std::format("Score coefficient: {}", player_attributes.score_coefficient),
        player_statistic[6], {source_stat_position.x, source_stat_position.y + (stat_padding * 6), 0, 0});
}

void Inventory::update(const PlayerCurrentAttributes& player_attributes, WeaponType current_weapon) {
    if (is_need_rescale) rescale_statistic(player_attributes, current_weapon);

    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };

    update_slot_selection(weapon_icon_texture, mouse_point);
    update_slot_selection(engine_icon_texture, mouse_point);
    update_slot_selection(shield_icon_texture, mouse_point);
}

void Inventory::handle_event(SDL_Event *application_event, std::vector<GameEvent> &event_queue) {
    if (application_event->type == SDL_EVENT_MOUSE_BUTTON_DOWN && application_event->button.button == SDL_BUTTON_LEFT) {
        for (auto& weapon : weapon_icon_texture) {
            if (weapon.selected) {
                GameEvent swap_event;
                swap_event.event_type = GameEventType::PLAYER_SWAP_WEAPON;
                swap_event.weapon_type = weapon.type;
                event_queue.push_back(swap_event);
                is_need_rescale = true;
                return;
            }
        }
        for (auto& engine : engine_icon_texture) {
            if (engine.selected) {
                GameEvent swap_event;
                swap_event.event_type = GameEventType::PLAYER_SWAP_ENGINE;
                swap_event.engine_type = engine.type;
                event_queue.push_back(swap_event);
                is_need_rescale = true;
                return;
            }
        }
        for (auto& shield : shield_icon_texture) {
            if (shield.selected) {
                GameEvent swap_event;
                swap_event.event_type = GameEventType::PLAYER_SWAP_SHIELD;
                swap_event.shield_type = shield.type;
                event_queue.push_back(swap_event);
                is_need_rescale = true;
                return;
            }
        }
    }
}

void Inventory::draw_inventory(SDL_Texture *player_texture,
    WeaponType current_player_weapon, EngineType current_player_engine, ShieldType current_player_shield) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_FRect fill_rect = {0, 0, static_cast<float>(window_width), static_cast<float>(window_height)};
    SDL_RenderFillRect(renderer, &fill_rect);

    for (auto& stat : player_statistic) {
        SDL_RenderTexture(renderer, stat.texture, nullptr, &stat.position);
    }

    SDL_RenderTexture(renderer, player_texture, nullptr, &player_position);

    size_t engine_index = static_cast<size_t>(current_player_engine);
    if (engine_index > 0) {
        SDL_FRect engine_sprite_rect = {0, 0,
            engine_icon_texture[engine_index - 1].size_frame,
            engine_icon_texture[engine_index - 1].size_frame};

        SDL_RenderTexture(renderer, engine_icon_texture[engine_index - 1].texture, &engine_sprite_rect, &player_position);
    }

    size_t weapon_index = static_cast<size_t>(current_player_weapon);
    if (weapon_index > 0) {
        SDL_FRect weapon_sprite_rect = {0, 0,
            weapon_icon_texture[weapon_index - 1].size_frame,
            weapon_icon_texture[weapon_index - 1].size_frame};
        SDL_RenderTexture(renderer, weapon_icon_texture[weapon_index - 1].texture, &weapon_sprite_rect, &player_position);
    }

    size_t shield_index = static_cast<size_t>(current_player_shield);
    if (shield_index > 0) {
        SDL_FRect shield_sprite_rect = {0, 0,
            shield_icon_texture[shield_index - 1].size_frame,
            shield_icon_texture[shield_index - 1].size_frame};

        const float shield_offset = 8.0f;
        SDL_FRect screen_pos = player_position;
        screen_pos.x -= shield_offset * 4;
        screen_pos.y -= shield_offset * 4;
        screen_pos.w = shield_icon_texture[shield_index - 1].size_frame * 4;
        screen_pos.h = shield_icon_texture[shield_index - 1].size_frame * 4;
        SDL_RenderTexture(renderer, shield_icon_texture[shield_index - 1].texture, &shield_sprite_rect, &screen_pos);
    }

    draw_slots(weapon_icon_texture, UpgradeType::Weapon, current_player_weapon);
    draw_slots(engine_icon_texture, UpgradeType::Engine, current_player_engine);
    draw_slots(shield_icon_texture, UpgradeType::Shield, current_player_shield);
}
