//
// Created by unrob on 09.07.2026.
//

#include "Game.h"

#include <algorithm>
#include <iostream>

#include "enemy/MobsFactory.hpp"

Game::Game(SDL_Renderer *renderer) : renderer(renderer) {
    player = std::make_unique<Player>(renderer);
    background = std::make_unique<Background>(renderer);
}

void Game::spawn_shot(const GameEvent& event) {
    std::unique_ptr<Shot> new_shot;
    auto& factory = WeaponFactory::get_instance();

    if (event.type == GameEventType::SPAWN_PLAYER_BULLET) {
        new_shot = factory.create_shot(
            player->get_current_weapon(),
            renderer,
            player->get_position(),
            player->get_player_angle()
        );
        player_shots.push_back(std::move(new_shot));
    }
    else if (event.type == GameEventType::SPAWN_ENEMY_BULLET) {
        new_shot = factory.create_shot(
            event.string_data,
            renderer,
            event.rect_data,
            event.double_data
        );
        enemies_shots.push_back(std::move(new_shot));
    }

}

void Game::spawn_enemy() {
    std::unique_ptr<Enemy> new_enemy;
    auto& factory = MobsFactory::get_instance();

    int mob_index = (static_cast<uint64_t>(xorshift32()) * 6) >> 32;
    new_enemy = factory.create_mob(mob_index, renderer, player->get_position(), &event_queue);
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

    for (auto& player_shot : player_shots) {
        player_shot->update(delta_time);
    }

    for (auto& enemy : enemies) {
        enemy->update(delta_time, player->get_position());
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


    //collisions
    for (auto& player_shot : player_shots) {
        if (player_shot->is_dead()) { continue; }

        for (auto& enemy : enemies) {
            if (enemy->is_dead()) { continue; }

            SDL_FRect s_rect = player_shot->get_position();
            SDL_FRect e_rect = enemy->get_position();

            if (SDL_HasRectIntersectionFloat(&s_rect, &e_rect)) {
                enemy->take_damage(player_shot->get_damage());
                player_shot->destroy();

                if (enemy->get_health() <= 0.0f) {
                    enemy->destroy();
                }
                break;
            }
        }
    }

    SDL_FRect player_pos = player->get_position();
    for (auto& enemy_shot: enemies_shots) {
        if (enemy_shot->is_dead()) { continue; }

        SDL_FRect s_rect = enemy_shot->get_position();

        if (SDL_HasRectIntersectionFloat(&s_rect, &player_pos)) {
            player->take_damage(enemy_shot->get_damage());
            enemy_shot->destroy();
            if (player->get_health() <= 0.0f) {
                //обработка конца игры
                std::cout << player->get_health() << std::endl;
            }
        }
    }


    //move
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

    enemies.erase(
    std::ranges::remove_if(enemies,
                           [](const std::unique_ptr<Enemy>& enemy) {
                               return enemy->is_dead();
                           }
    ).begin(),
    enemies.end()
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