//
// Created by unrob on 12.07.2026.
//

#ifndef SPACE_ADVENTURE_GAMEEVENT_H
#define SPACE_ADVENTURE_GAMEEVENT_H

#include <SDL3/SDL_rect.h>
#include <string>
#include "weapon/WeaponSystem.hpp"

// Типы событий, которые могут произойти
enum class GameEventType {
    SPAWN_PLAYER_BULLET,
    SPAWN_ENEMY_BULLET,
    PICKUP_COLLECT_UPGRADE,
    PLAYER_SWAP_WEAPON,
    PLAYER_SWAP_ENGINE,
    PLAYER_SWAP_SHIELD,
    PLAYER_DIED,
    TOTAL_BONUS_CHANGED
};

// Сама команда/событие, несущая данные
struct GameEvent {
    GameEventType event_type;
    WeaponType weapon_type;
    EngineType engine_type;
    ShieldType shield_type;
    SDL_FRect rect_data{0, 0, 0, 0};
    double double_data{0.0};
    int int_data{0};
    std::string string_data;
};

#endif //SPACE_ADVENTURE_GAMEEVENT_H