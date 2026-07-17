//
// Created by unrob on 14.07.2026.
//

#include "Enemy.h"
#include <iostream>
#include <random>
#include <cmath>
#include <utility>

Enemy::Enemy(SDL_Renderer* renderer, const SDL_FRect& player_position,
             std::vector<GameEvent>* event_queue,
             std::string enemy_weapon_type, const char* file_path,
             float width, float height, float total_frame, float speed, float health)
    : renderer(renderer),
      event_queue(event_queue),
      enemy_weapon_type(std::move(enemy_weapon_type)),
      enemy_texture_width(width),
      enemy_texture_height(height),
      total_frame(total_frame),
      speed(speed),
      health(health) {

    init_enemy(player_position, file_path);

    if (enemy_weapon_type == "basic") attack_interval = 0.2f;
    else if (enemy_weapon_type == "plasma") attack_interval = 0.8f;
    else if (enemy_weapon_type == "rocket") attack_interval = 0.6f;
    else if (enemy_weapon_type == "laser") attack_interval = 0.4f;
    else attack_interval = 1.0f;
}

void Enemy::init_enemy(const SDL_FRect& player_position, const char* file_path) {
    enemy_texture = IMG_LoadTexture(renderer, file_path);
    if (!enemy_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> distrib(0.0, 2.0 * M_PI);
    double angle = distrib(gen);

    enemy_position = {
        player_position.x + static_cast<float>(std::cos(angle)) * spawn_dist,
        player_position.y + static_cast<float>(std::sin(angle)) * spawn_dist,
        enemy_texture_width, enemy_texture_height
    };
}

Enemy::~Enemy() {
    if (enemy_texture) {
        SDL_DestroyTexture(enemy_texture);
    }
}

void Enemy::update(float delta_time, SDL_FRect player_position) {
    float enemy_center_x = enemy_position.x + (enemy_position.w / 2.0f);
    float enemy_center_y = enemy_position.y + (enemy_position.h / 2.0f);

    float player_center_x = player_position.x + (player_position.w / 2.0f);
    float player_center_y = player_position.y + (player_position.h / 2.0f);

    float delta_x = player_center_x - enemy_center_x;
    float delta_y = player_center_y - enemy_center_y;

    if (std::sqrt(delta_x * delta_x + delta_y * delta_y) > 10.0f) {
        float radians = std::atan2(delta_y, delta_x);
        enemy_angle = radians * (180.0f / M_PI) + 90.0f;

        enemy_position.x += std::cos(radians) * delta_time * speed;
        enemy_position.y += std::sin(radians) * delta_time * speed;
    }

    attack_timer += delta_time;
    if (attack_timer >= attack_interval) {
        shoot();
        attack_timer -= attack_interval;
    }
}

void Enemy::draw_enemy(float camera_x, float camera_y) {
    if (enemy_texture) {
        SDL_FRect screen_pos = enemy_position;
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;

        SDL_RenderTextureRotated(renderer, enemy_texture, nullptr, &screen_pos, enemy_angle, nullptr, SDL_FLIP_NONE);
    }
}

void Enemy::shoot() {
    if (!event_queue) { return; }

    GameEvent event;
    event.type = GameEventType::SPAWN_ENEMY_BULLET;
    event.rect_data = enemy_position;
    event.double_data = enemy_angle;
    event.string_data = enemy_weapon_type;

    event_queue->push_back(event);
}
