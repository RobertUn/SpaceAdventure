//
// Created by unrob on 09.07.2026.
//

#ifndef SPACE_ADVENTURE_GAME_H
#define SPACE_ADVENTURE_GAME_H

#include "player/Player.h"
#include "background/Background.h"
#include "enemy/Mobs.h"
#include "weapon/WeaponSystem.hpp"
#include "player/HotBar.h"
#include <memory>
#include <vector>

class Game {
private:
    SDL_Renderer *renderer = nullptr;
    int window_width;
    int window_height;

    std::unique_ptr<Background> background;
    std::unique_ptr<Player> player;
    std::unique_ptr<HotBar> hotbar;
    std::vector<std::unique_ptr<Shot>> player_shots;
    std::vector<std::unique_ptr<Shot>> enemies_shots;

    std::vector<GameEvent> event_queue;

    float camera_x = 0.0f;
    float camera_y = 0.0f;
    float camera_smooth_speed = 5.0f;

    float enemy_spawn_timer = 0.0f;
    float enemy_spawn_cooldown = 1.0f;
    int enemy_limit = 100;
    std::vector<std::unique_ptr<Enemy>> enemies;

    void spawn_shot(const GameEvent& event);
    void spawn_enemy();

    void update_collisions();
    void update_player_move(float delta_time);
    void update_clen();

public:
    Game(SDL_Renderer *renderer, int window_width, int window_height);
    ~Game() = default;

    void update(float delta_time);
    void process_events();
    void handle_event(SDL_Event *event) const;
    void draw_game() const;
};

#endif //SPACE_ADVENTURE_GAME_H