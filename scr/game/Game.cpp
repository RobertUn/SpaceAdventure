//
// Created by unrob on 09.07.2026.
//

#include "Game.h"

#include <algorithm>
#include <iostream>

Game::Game(SDL_Renderer *renderer) : renderer(renderer) {
    player = std::make_unique<Player>(renderer);
    background = std::make_unique<Background>(renderer);
}

void Game::spawn_shot() {
    std::unique_ptr<Shot> new_shot = player->spawn_shot();
    if (new_shot) {
        shots.push_back(std::move(new_shot));
    }
}

void Game::spawn_enemy() {
    auto new_enemy = std::make_unique<Enemy>(renderer, player->get_position(), "basic",
        "../assets/entities/Enemy Ship/Nautolan Ship - Battlecruiser - Base.png",
        128.0f, 128.0f, 1, 2000.0f);
    if (new_enemy) {
        enemies.push_back(std::move(new_enemy));
    }
}

void Game::draw_game() {
    background->draw_background(camera_x, camera_y);
    player->draw_player(camera_x, camera_y);

    for (auto& shot : shots) {
        shot->draw_shot(camera_x, camera_y);
    }

    for (auto& enemy : enemies) {
        enemy->draw_enemy(camera_x, camera_y);
    }
}

void Game::update(float delta_time) {
    player->update(delta_time, event_queue);
    background->update(camera_x, camera_y);

    SDL_FRect player_pos = player->get_position();

    for (auto& shot : shots) {
        shot->update(delta_time);
    }

    for (auto& enemy : enemies) {
        enemy->update(delta_time, player_pos);
    }

    enemy_spawn_timer += delta_time;
    if (enemy_spawn_timer >= enemy_spawn_cooldown && enemies.size() <= enemy_limit) {
        spawn_enemy();
        enemy_spawn_timer -= enemy_spawn_cooldown;
    }

    process_events();

    float target_x = player_pos.x + (player_pos.w / 2.0f) - (1920.0f / 2.0f);
    float target_y = player_pos.y + (player_pos.h / 2.0f) - (1080.0f / 2.0f);
    camera_x += (target_x - camera_x) * camera_smooth_speed * delta_time;
    camera_y += (target_y - camera_y) * camera_smooth_speed * delta_time;

    //clear
    shots.erase(
        std::ranges::remove_if(shots,
                               [](const std::unique_ptr<Shot>& shot) {
                                   return shot->is_dead();
                               }
        ).begin(),
        shots.end()
    );
}

void Game::process_events() {
    for (const auto& event : event_queue) {
        switch (event.type) {
            case GameEventType::SPAWN_PLAYER_BULLET:
                spawn_shot();
                break;
            default:
                break;
        }
    }
    event_queue.clear();
}

void Game::handle_event(SDL_Event *event) {
    if (event->key.key == SDLK_ESCAPE) {
        return;
        // обработка паузы
    }
    player->handle_event(event);
}
