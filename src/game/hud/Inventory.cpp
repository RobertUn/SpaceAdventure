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

    calculate_positions(weapon_icon_texture, std::array<float, 4>{ 0.0f, 6.6f, 3.3f, 10.0f });
    calculate_positions(engine_icon_texture, std::array<float, 4>{ 20.0f, 46.6f, 73.3f, 100.0f });
    calculate_positions(shield_icon_texture, std::array<float, 4>{ 200.0f, 226.6f, 253.3f, 280.0f });

    player_position = {
        (window_width / 2.0f) - (player_size / 2.0f), (window_height / 2.0f) - (player_size / 2.0f), player_size, player_size
    };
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
}

void Inventory::update() {
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_FPoint mouse_point = { mouse_x, mouse_y };

    update_slot_selection(weapon_icon_texture, mouse_point);
    update_slot_selection(engine_icon_texture, mouse_point);
    update_slot_selection(shield_icon_texture, mouse_point);
}

void Inventory::draw_inventory(SDL_Texture *player_texture, WeaponType current_player_weapon, EngineType current_player_engine, ShieldType current_player_shield) {
    SDL_RenderTexture(renderer, player_texture, nullptr, &player_position);
    draw_slots(weapon_icon_texture, UpgradeType::Weapon, current_player_weapon);
    draw_slots(engine_icon_texture, UpgradeType::Engine, current_player_engine);
    draw_slots(shield_icon_texture, UpgradeType::Shield, current_player_shield);
}
