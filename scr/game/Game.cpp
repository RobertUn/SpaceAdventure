//
// Created by unrob on 08.07.2026.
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
    player->draw_player();
}

void Game::update(float delta_time) {
    player->update(delta_time);
}

void Game::handle_event(SDL_Event *event) {
    if (event->key.key == SDLK_ESCAPE) {
        return;
        // обработка паузы
    }
    player->handle_event(event);
}
