//
// Created by unrob on 26.08.2026.
//

#ifndef SPACE_ADVENTURE_INVENTORY_H
#define SPACE_ADVENTURE_INVENTORY_H

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <vector>
#include "../GameEvent.h"

class Inventory {
private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* unlock_shell_texture = nullptr;
    SDL_Texture* lock_shell_texture = nullptr;
    SDL_Texture* current_shell_texture = nullptr;
    SDL_Texture* selected_shell_texture = nullptr;
    SDL_Texture* player_shell_texture = nullptr;

    struct EngineIconTexture {
        EngineType engine_type = EngineType::None;
        SDL_Texture* engine_texture = nullptr;
        SDL_FRect engine_position{};
        bool selected = false;
    };
    std::array<EngineIconTexture, 4> engine_icon_texture = {
        EngineIconTexture{EngineType::Basic, nullptr, {}},
        EngineIconTexture{EngineType::Plasma, nullptr, {}},
        EngineIconTexture{EngineType::Burst, nullptr, {}},
        EngineIconTexture{EngineType::Supercharged, nullptr, {}}
    };

    struct ShieldIconTexture {
        ShieldType shield_type = ShieldType::None;
        SDL_Texture* shield_texture = nullptr;
        SDL_FRect shield_position{};
        bool selected = false;
    };
    std::array<ShieldIconTexture, 4> shield_icon_texture = {
        ShieldIconTexture{ShieldType::Basic, nullptr, {}},
        ShieldIconTexture{ShieldType::Sphere, nullptr, {}},
        ShieldIconTexture{ShieldType::God, nullptr, {}},
        ShieldIconTexture{ShieldType::Round, nullptr, {}}
    };

    int window_width;
    int window_height;
    SDL_FRect player_position{};
    float inv_radius = 300.f;
    SDL_FRect engine_sprite_rect = {0, 0, 48, 48};
    SDL_FRect shield_sprite_rect = {0, 0, 64, 64};
    float player_size = 192.0f;
    float slot_size = 128.0f;
    float padding = 8.0f;
    SDL_FRect inventory_start_position;

public:
    Inventory(SDL_Renderer *renderer, int window_width, int window_height);
    ~Inventory();

    void update();
    void draw_inventory(SDL_Texture* player_texture, WeaponType current_player_weapon,
        EngineType current_player_engine, ShieldType current_player_shield);
    void handle_event(SDL_Event *application_event, std::vector<GameEvent>& event_queue);
};


#endif //SPACE_ADVENTURE_INVENTORY_H