//
// Created by unrob on 09.07.2026.
//

#include "Game.h"
#include <iostream>

Game::Game(SDL_Renderer *renderer) : renderer(renderer) {
    player = std::make_unique<Player>(renderer);
}

void Game::draw_backgroung() {
    std::cout << "Game Draw" << std::endl;
}

void Game::draw_game() {
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
    SDL_RenderClear(renderer);


    //test
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_FRect a_w = {100, 100, 144, 144};
    SDL_FRect a_s = a_w;
    a_s.x -= camera_x;
    a_s.y -= camera_y;
    SDL_RenderFillRect(renderer, &a_s);
    //


    player->draw_player(camera_x, camera_y);
}

void Game::update(float delta_time) {
    player->update(delta_time);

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