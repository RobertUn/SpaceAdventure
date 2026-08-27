//
// Created by unrob on 22.07.2026.
//

#include "HotBar.h"

HotBar::HotBar(SDL_Renderer *renderer, std::vector<GameEvent>* event_queue, int window_width, int window_height)
    : renderer(renderer), event_queue(event_queue), window_width(window_width), window_height(window_height) {
    unlock_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/base_icon.png");
    lock_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/lock_icon.png");
    current_shell_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/current_icon.png");

    weapon_icon_texture[0].weapon_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/BasicShot_icon.png");
    weapon_icon_texture[1].weapon_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/PlasmaShot_icon.png");
    weapon_icon_texture[2].weapon_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/RocketShot_icon.png");
    weapon_icon_texture[3].weapon_texture = IMG_LoadTexture(renderer, "../assets/player/HUD/HotBar/LaserShot_icon.png");

    hotbar_start_position.x = (static_cast<float>(window_width) - ((4 * slot_size) + (3 * padding))) / 2.0f;
    hotbar_start_position.y = static_cast<float>(window_height) - slot_size - 20.0f;
    hotbar_start_position.w = slot_size;
    hotbar_start_position.h = slot_size;
}

HotBar::~HotBar() {
    if (unlock_shell_texture) { SDL_DestroyTexture(unlock_shell_texture); }
    if (lock_shell_texture) { SDL_DestroyTexture(lock_shell_texture); }
    if (current_shell_texture) { SDL_DestroyTexture(current_shell_texture); }

    for (const auto tex : weapon_icon_texture) {
        if (tex.weapon_texture) { SDL_DestroyTexture(tex.weapon_texture); }
    }
}

void HotBar::draw_hot_bar(WeaponType current_player_weapon) {
    for (int i = 0; i < weapon_icon_texture.size(); i++) {
        SDL_FRect current_icon_position = {hotbar_start_position.x + static_cast<float>(i) * (slot_size + padding),
            hotbar_start_position.y, hotbar_start_position.w, hotbar_start_position.h};
        if (UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, weapon_icon_texture[i].weapon_type)->is_unlocked) {
            if (weapon_icon_texture[i].weapon_type == current_player_weapon) {
                SDL_RenderTexture(renderer, current_shell_texture, nullptr, &current_icon_position);
            }
            else {
                SDL_RenderTexture(renderer, unlock_shell_texture, nullptr, &current_icon_position);
            }
        }
        else {
            SDL_RenderTexture(renderer, lock_shell_texture, nullptr, &current_icon_position);
        }
        SDL_RenderTexture(renderer, weapon_icon_texture[i].weapon_texture, nullptr, &current_icon_position);
    }
}

void HotBar::handle_event(SDL_Event *event) {
    if (event->type == SDL_EVENT_KEY_DOWN) {
        int target_slot = -1;
        if (event->key.key == SDLK_1) { target_slot = 0; }
        if (event->key.key == SDLK_2) { target_slot = 1; }
        if (event->key.key == SDLK_3) { target_slot = 2; }
        if (event->key.key == SDLK_4) { target_slot = 3; }

        if (target_slot > -1) {
            GameEvent swap_event;
            swap_event.event_type = GameEventType::PLAYER_SWAP_WEAPON;
            swap_event.weapon_type = weapon_icon_texture[target_slot].weapon_type;
            event_queue->push_back(swap_event);
        }
    }
}
