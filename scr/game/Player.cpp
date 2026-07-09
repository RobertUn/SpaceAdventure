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

void Player::handle_event(SDL_Event *event) {
    if (event->key.key == SDLK_R) {
        std::cerr << "Player::handle_event" << std::endl;
    }
}

void Player::update(float delta_time) {
    const bool *keys = SDL_GetKeyboardState(nullptr);

    float move_x = 0.0f;
    float move_y = 0.0f;

    if (keys[SDL_SCANCODE_W]) move_y -= 1.0f;
    if (keys[SDL_SCANCODE_S]) move_y += 1.0f;
    if (keys[SDL_SCANCODE_A]) move_x -= 1.0f;
    if (keys[SDL_SCANCODE_D]) move_x += 1.0f;

    // НОРМАЛИЗАЦИЯ
    if (move_x != 0.0f and move_y != 0.0f) {
        move_x *= 0.7071067f;
        move_y *= 0.7071067f;
    }

    player_pos.x += move_x * player_speed * delta_time;
    player_pos.y += move_y * player_speed * delta_time;
}

void Player::draw_player() {
    if (player_texture) {
        SDL_RenderTexture(renderer, player_texture, nullptr, &player_pos);
    }
}