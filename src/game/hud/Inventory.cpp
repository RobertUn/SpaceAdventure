//
// Created by unrob on 26.08.2026.
//

#include <cmath>
#include "Inventory.h"

Inventory::Inventory(SDL_Renderer *renderer, int window_width, int window_height) :
                renderer(renderer), window_width(window_width), window_height(window_height) {
    unlock_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/base_icon.png");
    lock_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/lock_icon.png");
    current_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/current_icon.png");
    selected_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/inventory/selected_icon.png");
    player_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/InfoBar/shell_idle.png");

    for (auto& i : engine_icon_texture) {
        i.engine_texture = IMG_LoadTexture(renderer,
            UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, i.engine_type)->upgrade_file_path.c_str());
    }
    for (auto& i : shield_icon_texture) {
        i.shield_texture = IMG_LoadTexture(renderer,
            UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Shield, i.shield_type)->upgrade_file_path.c_str());
    }
    float s_c_x = window_width / 2.0f;
    float s_c_y = window_height / 2.0f;

    player_position = {
        s_c_x - (player_size / 2.0f), s_c_y - (player_size / 2.0f), player_size, player_size
    };

    std::array<float, 4> engines_angle = { 20.0f, 46.6f, 73.3f, 100.0f };
    for (size_t i = 0; i < engines_angle.size(); i++) {
        float angle_rad = engines_angle[i] * (std::numbers::pi / 180.0f);
        float slot_x = s_c_x + inv_radius * std::cos(angle_rad);
        float slot_y = s_c_y + inv_radius * std::sin(angle_rad);

        engine_icon_texture[i].engine_position = {
            slot_x - (slot_size / 2.0f), slot_y - (slot_size / 2.0f), slot_size, slot_size
        };
    }

    std::array<float, 4> shield_angle = { 200.0f, 226.6f, 253.3f, 280.0f };
    for (size_t i = 0; i < shield_angle.size(); i++) {
        float angle_rad = shield_angle[i] * (std::numbers::pi / 180.0f);
        float slot_x = s_c_x + inv_radius * std::cos(angle_rad);
        float slot_y = s_c_y + inv_radius * std::sin(angle_rad);

        shield_icon_texture[i].shield_position = {
            slot_x - (slot_size / 2.0f), slot_y - (slot_size / 2.0f), slot_size, slot_size
        };
    }
}

Inventory::~Inventory() {
    SDL_DestroyTexture(unlock_shell_texture);
    SDL_DestroyTexture(lock_shell_texture);
    SDL_DestroyTexture(current_shell_texture);
    SDL_DestroyTexture(player_shell_texture);
    for (auto& texture : engine_icon_texture) {
        SDL_DestroyTexture(texture.engine_texture);
    }
    for (auto& texture : shield_icon_texture) {
        SDL_DestroyTexture(texture.shield_texture);
    }
}

void Inventory::update() {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };

    for (auto& texture : engine_icon_texture) {
        if (SDL_PointInRectFloat(&mouse_point, &texture.engine_position)) {
            texture.selected = true;
        }
        else {
            texture.selected = false;
        }
    }

    for (auto& texture : shield_icon_texture) {
        if (SDL_PointInRectFloat(&mouse_point, &texture.shield_position)) {
            texture.selected = true;
        }
        else {
            texture.selected = false;
        }
    }
}

void Inventory::draw_inventory(SDL_Texture *player_texture, WeaponType current_player_weapon, EngineType current_player_engine, ShieldType current_player_shield) {
    SDL_RenderTexture(renderer, player_texture, nullptr, &player_position);
    for (auto& texture : engine_icon_texture) {
        if (texture.selected) {
            SDL_RenderTexture(renderer, selected_shell_texture, nullptr, &texture.engine_position);
        }
        else if (UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Engine, texture.engine_type)->is_unlocked) {
            if (texture.engine_type == current_player_engine) {
                SDL_RenderTexture(renderer, current_shell_texture, nullptr, &texture.engine_position);
            }
            else {
                SDL_RenderTexture(renderer, unlock_shell_texture, nullptr, &texture.engine_position);
            }
        }
        else {
            SDL_RenderTexture(renderer, lock_shell_texture, nullptr, &texture.engine_position);
        }
        SDL_RenderTexture(renderer, texture.engine_texture, &engine_sprite_rect, &texture.engine_position);
    }
    for (auto& texture : shield_icon_texture) {
        //такая же логика рамок ждет щиты
        SDL_RenderTexture(renderer, texture.shield_texture, &shield_sprite_rect, &texture.shield_position);
    }
}
