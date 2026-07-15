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

void Game::spawn_shot(const GameEvent& event) {
    std::unique_ptr<Shot> new_shot;
    auto& factory = WeaponFactory::get_instance();

    if (event.type == GameEventType::SPAWN_PLAYER_BULLET) {
        new_shot = factory.create_weapon(
            player->get_current_weapon(),
            renderer,
            player->get_position(),
            player->get_player_angle()
        );
        player_shots.push_back(std::move(new_shot));
    }
    else if (event.type == GameEventType::SPAWN_ENEMY_BULLET) {
        std::cout << "Creating enemy shot at: ("
              << event.rect_data.x << ", " << event.rect_data.y << ")"
              << std::endl;
        new_shot = factory.create_weapon(
            event.string_data,
            renderer,
            event.rect_data,
            event.double_data
        );
        enemies_shots.push_back(std::move(new_shot));
    }

}

void Game::spawn_enemy() {
    auto new_enemy = std::make_unique<Enemy>(
        renderer,
        player->get_position(),
        "basic",
        "../assets/entities/Enemy Ship/Nautolan Ship - Battlecruiser - Base.png",
        128.0f, 128.0f, 1, 750.0f,
        &event_queue
    );

    if (new_enemy) {
        enemies.push_back(std::move(new_enemy));
    }
}

void Game::draw_game() {
    background->draw_background(camera_x, camera_y);
    player->draw_player(camera_x, camera_y);

    for (auto& player_shot : player_shots) {
        player_shot->draw_shot(camera_x, camera_y);
    }

    for (auto& enemy : enemies) {
        enemy->draw_enemy(camera_x, camera_y);
    }
    for (auto& enemy_shot : enemies_shots) {
        enemy_shot->draw_shot(camera_x, camera_y);
    }
}

void Game::update(float delta_time) {
    player->update(delta_time, event_queue);
    background->update(camera_x, camera_y);

    SDL_FRect player_pos = player->get_position();

    for (auto& player_shot : player_shots) {
        player_shot->update(delta_time);
    }

    for (auto& enemy : enemies) {
        enemy->update(delta_time, player_pos);
    }
    for (auto& enemy_shot : enemies_shots) {
        enemy_shot->update(delta_time);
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
    player_shots.erase(
        std::ranges::remove_if(player_shots,
                               [](const std::unique_ptr<Shot>& shot) {
                                   return shot->is_dead();
                               }
        ).begin(),
        player_shots.end()
    );

    enemies_shots.erase(
    std::ranges::remove_if(enemies_shots,
                           [](const std::unique_ptr<Shot>& shot) {
                               return shot->is_dead();
                           }
    ).begin(),
    enemies_shots.end()
    );
}

void Game::process_events() {
    for (const auto& event : event_queue) {
        switch (event.type) {
            case GameEventType::SPAWN_PLAYER_BULLET:
            case GameEventType::SPAWN_ENEMY_BULLET:
                spawn_shot(event);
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
