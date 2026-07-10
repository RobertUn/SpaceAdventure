//
// Created by unrob on 09.07.2026.
//

#include "Game.h"
#include <iostream>

Game::Game(SDL_Renderer *renderer) : renderer(renderer) {
    player = std::make_unique<Player>(renderer);
    background = std::make_unique<Background>(renderer);
}

void Game::draw_game() {
    background->draw_background(camera_x, camera_y);
    player->draw_player(camera_x, camera_y);
}

void Game::update(float delta_time) {
    player->update(delta_time);
    background->update(delta_time, player->get_position());

    //camera
    SDL_FRect player_pos = player->get_position();

    float target_x = player_pos.x + (player_pos.w / 2.0f) - (2000.0f / 2.0f);
    float target_y = player_pos.y + (player_pos.h / 2.0f) - (1000.0f / 2.0f);

    camera_x += (target_x - camera_x) * camera_smooth_speed * delta_time;
    camera_y += (target_y - camera_y) * camera_smooth_speed * delta_time;
}

void Game::handle_event(SDL_Event *event) {
    if (event->key.key == SDLK_ESCAPE) {
        return;
        // обработка паузы
    }
    player->handle_event(event);
}