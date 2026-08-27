//
// Created by unrob on 22.07.2026.
//

#ifndef SPACE_ADVENTURE_HUD_H
#define SPACE_ADVENTURE_HUD_H

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include "../weapon/WeaponSystem.hpp"
#include <vector>
#include "../GameEvent.h"
#include "../player/upgrades/UpgradeDataManager.hpp"

class HotBar {
private:
    SDL_Renderer* renderer = nullptr;
    std::vector<GameEvent>* event_queue = nullptr;
    SDL_Texture* unlock_shell_texture = nullptr;
    SDL_Texture* lock_shell_texture = nullptr;
    SDL_Texture* current_shell_texture = nullptr;
    struct WeaponIconTexture {
        WeaponType weapon_type;
        SDL_Texture* weapon_texture;
    };
    std::array<WeaponIconTexture, 4> weapon_icon_texture = {
        WeaponIconTexture{WeaponType::Basic, nullptr},
        WeaponIconTexture{WeaponType::Plasma, nullptr},
        WeaponIconTexture{WeaponType::PlayerRocket, nullptr},
        WeaponIconTexture{WeaponType::Laser, nullptr}
    };

    int window_width;
    int window_height;
    float slot_size = 160.0f;
    float padding = 10.0f;
    SDL_FRect hotbar_start_position;

public:
    HotBar(SDL_Renderer* renderer, std::vector<GameEvent>* event_queue, int window_width, int window_height);
    ~HotBar();

    void draw_hot_bar(WeaponType current_player_weapon);
    void handle_event(SDL_Event *event);
};


#endif //SPACE_ADVENTURE_HUD_H