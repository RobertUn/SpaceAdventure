//
// Created by unrob on 08.07.2026.
//

#include "Player.h"
#include <cmath>

Player::Player(SDL_Renderer *renderer) : renderer(renderer) {
    player_texture = IMG_LoadTexture(renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Full health.png");
    if (!player_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    weapon_system = WeaponSystem {
        { 0.2f, [this, renderer]() {
            return std::make_unique<BasicShot>(renderer, player_position, player_degrees, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Auto cannon bullet.png");;
        }},
        { 0.8f, [this, renderer]() {
            return std::make_unique<BigGunShot>(renderer, player_position, player_degrees, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Big Space Gun.png");;
        }},
        { 0.6f, [this, renderer]() {
            return std::make_unique<RocketShot>(renderer, player_position, player_degrees, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Rocket.png");;
        }},
        { 0.4f, [this, renderer]() {
            return std::make_unique<LaserShot>(renderer, player_position, player_degrees, "../assets/player/Main ship weapons/Main ship weapon - Projectile - Zapper.png");;
        }},
    };
    attack_interval = weapon_system.get_interval_by_name(current_weapon);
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

void Player::update(float delta_time, std::vector<GameEvent> &events) {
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

    player_position.x += move_x * player_speed * delta_time;
    player_position.y += move_y * player_speed * delta_time;


    //attack
    if (attack_timer < attack_interval) {
        attack_timer += delta_time;
    }

    if (SDL_GetMouseState(nullptr, nullptr) && SDL_BUTTON_MASK(SDL_BUTTON_LEFT) && attack_timer >= attack_interval) {
        GameEvent shot_event;
        shot_event.type = GameEventType::SPAWN_PLAYER_BULLET;
        shot_event.rect_data = player_position;

        events.push_back(shot_event);
        attack_timer -= attack_interval;
    }
}

void Player::draw_player(float camera_x, float camera_y) {
    if (player_texture) {
        // Сначала переводим позицию корабля из мира на экран
        SDL_FRect screen_pos = player_position;
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;

        // Находим геометрический центр корабля на экране
        float center_player_x = screen_pos.x + (player_position.w / 2.0f);
        float center_player_y = screen_pos.y + (player_position.h / 2.0f);

        // Вычисляем вектор ОТ игрока К мыши (Мышь - Игрок)
        float mouse_x, mouse_y;
        SDL_GetMouseState(&mouse_x, &mouse_y);

        float delta_x = mouse_x - center_player_x;
        float delta_y = mouse_y - center_player_y;

        // Считаем угол
        float radians = std::atan2(delta_y, delta_x);
        player_degrees = radians * (180.0f / M_PI);

        // Коррекция на 90 градусов, если носик спрайта изначально смотрит вверх
        player_degrees += 90.0;

        SDL_RenderTextureRotated(renderer, player_texture, nullptr, &screen_pos, player_degrees, nullptr, SDL_FLIP_NONE);
    }
}

SDL_FRect Player::get_position() {
    return player_position;
}

double Player::get_degrees() const {
    return player_degrees;
}
