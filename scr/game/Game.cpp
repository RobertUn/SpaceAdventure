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

void Game::handle_event(SDL_Event* event) {
    //игра сама должна проверять ивенты типа паузы или еще чего
    player->handle_event(event);
}
