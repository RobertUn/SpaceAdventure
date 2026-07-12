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

void Game::draw_game() {
    background->draw_background(camera_x, camera_y);
    player->draw_player(camera_x, camera_y);

    for (auto& shot : shots) {
        shot->draw_shot(camera_x, camera_y);
        std::cout << shots.size() << std::endl;
    }
}

void Game::spawn_bullet() {
    auto new_shot = std::make_unique<Shot>(renderer, player->get_position(), player->get_degrees());
    shots.push_back(std::move(new_shot));
}

void Game::update(float delta_time) {
    SDL_FRect player_pos = player->get_position();

    player->update(delta_time, event_queue);
    background->update(camera_x, camera_y);

    for (auto& shot : shots) {
        shot->update(delta_time);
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
                spawn_bullet();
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