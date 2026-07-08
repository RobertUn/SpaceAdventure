//
// Created by unrob on 08.07.2026.
//

#include "Player.h"

Player::Player(SDL_Renderer *renderer) : renderer(renderer) {
    player_texture = IMG_LoadTexture(renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Full health.png");
    if (!player_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }
}

Player::~Player() {
    if (player_texture) {
        SDL_DestroyTexture(player_texture);
    }
}

void Player::handle_event(SDL_Event* event) {
    std::cout << "Player::handle_events" << std::endl;
}

void Player::draw_player() {
    if (player_texture) {
        SDL_RenderTexture(renderer, player_texture, nullptr, &player_pos);
    }
}