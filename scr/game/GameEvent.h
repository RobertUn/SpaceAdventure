//
// Created by unrob on 12.07.2026.
//

#ifndef SPACE_ADVENTURE_GAMEEVENT_H
#define SPACE_ADVENTURE_GAMEEVENT_H

#include <SDL3/SDL_rect.h>

// Типы событий, которые могут произойти
enum class GameEventType {
    SPAWN_PLAYER_BULLET,
    SPAWN_ENEMY_BULLET,
    PICKUP_COLLECT_UPGRADE,
    PLAYER_DIED
};

// Сама команда/событие, несущая данные
struct GameEvent {
    GameEventType type;

    // Универсальные данные для разных событий.
    // Нам понадобятся координаты, размеры и, например, угол или тип улучшения.
    SDL_FRect rect_data{0, 0, 0, 0};
    double double_data{0.0};
    int int_data{0};
};

#endif //SPACE_ADVENTURE_GAMEEVENT_H