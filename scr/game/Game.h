//
// Created by unrob on 09.07.2026.
//

#ifndef SPACE_ADVENTURE_GAME_H
#define SPACE_ADVENTURE_GAME_H

#include "player/Player.h"
#include "background/Background.h"
#include "enemy/Mobs.h"
#include "player/WeaponSystem.hpp"
#include <memory>
#include <vector>

class Game {
private:
    SDL_Renderer *renderer = nullptr;
    std::unique_ptr<Background> background;
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Shot>> player_shots;
    std::vector<std::unique_ptr<Shot>> enemies_shots;

    std::vector<GameEvent> event_queue;

    float camera_x;
    float camera_y;
    float camera_smooth_speed = 5.0f;

    float enemy_spawn_timer = 0.0f;
    float enemy_spawn_cooldown = 5.0f;
    int enemy_limit = 100;
    std::vector<std::unique_ptr<Enemy>> enemies;

    void spawn_shot(const GameEvent& event);
    void spawn_enemy();

public:
    Game(SDL_Renderer *renderer);
    ~Game() = default;

    void handle_event(SDL_Event *event);

    void update(float delta_time);
    void process_events();
    void draw_game();
};

#endif //SPACE_ADVENTURE_GAME_H