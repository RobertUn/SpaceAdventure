//
// Created by unrob on 11.07.2026.
//

#include <iostream>
#include <cmath>
#include "Shot.h"
#include <SDL3_image/SDL_image.h>

Shot::Shot(SDL_Renderer *renderer, const SDL_FRect& player_position, double degrees,
           const char* file_path, float width, float height, float total_frame,
           float speed, float damage)
    : renderer(renderer), shot_angle(degrees), shot_texture_width(width),
      shot_texture_height(height), total_frame(total_frame), speed(speed), damage(damage)  {

    init_shot(player_position, file_path);
}

void Shot::init_shot(const SDL_FRect &player_position, const char* file_path) {
    shot_texture = IMG_LoadTexture(renderer, file_path);
    if (!shot_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    shot_position = {
        player_position.x + (player_position.w / 2) - (shot_texture_width / 2),
        player_position.y + (player_position.h / 2) - (shot_texture_height / 2),
        shot_texture_width, shot_texture_height
    };

    double radians = (shot_angle - 90.0f) * (M_PI / 180.0f);
    velocity_x = std::cos(radians) * speed;
    velocity_y = std::sin(radians) * speed;
}

Shot::~Shot() {
    if (shot_texture) {
        SDL_DestroyTexture(shot_texture);
    }
}

void Shot::update(float delta_time) {
    shot_position.x += static_cast<float>(velocity_x * delta_time);
    shot_position.y += static_cast<float>(velocity_y * delta_time);

    timer += delta_time;
    if (timer >= frame_duration) {
        timer = 0.0f;
        current_frame = (current_frame + 1) % total_frame;
    }

    life_time -= delta_time;
    if (life_time <= 0.0f) {
        is_shot_dead = true;
    }
}

void Shot::draw_shot(float camera_x, float camera_y) {
    if (shot_texture) {
        SDL_FRect screen_pos = shot_position;
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;

        // ВНИМАНИЕ!!! РАЗМЕР ТЕКСТУРЫ В shot_position И ЗДЕСЬ РАЗНЫЕ ВЕЩИ! ЗДЕСЬ РЕЧЬ ИДЕТ О РАЗМЕРЕ СПРАЙТА ТЕКСТУРЫ ДЛЯ ОТОБРАЖЕНИЯ АНИМАЦИИ
        SDL_FRect sprite_rect;
        sprite_rect.x = static_cast<float>(current_frame * 32);
        sprite_rect.y = 0;
        sprite_rect.w = 32;
        sprite_rect.h = 32;

        SDL_RenderTextureRotated(renderer, shot_texture, &sprite_rect, &screen_pos, shot_angle, nullptr, SDL_FLIP_NONE);
    }
}


BasicShot::BasicShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path) :
    Shot(renderer, player_position, degrees, file_path, 32.0f, 32.0f, 4, 2000.0f, 50.0f) {
    //init_shot(player_position, file_path);
}

PlasmaShot::PlasmaShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path) :
    Shot(renderer, player_position, degrees, file_path, 256.0f, 256.0f, 10, 1000.0f, 100.0f) {
    //init_shot(player_position, file_path);
}

RocketShot::RocketShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path) :
    Shot(renderer, player_position, degrees, file_path, 64.0f, 64.0f, 3, 750.0f, 200.0f) {
    //init_shot(player_position, file_path);
}

LaserShot::LaserShot(SDL_Renderer* renderer, const SDL_FRect& player_position, double degrees, const char* file_path) :
    Shot(renderer, player_position, degrees, file_path, 96.0f, 96.0f, 8, 1500.0f, 150.0f) {
    //init_shot(player_position, file_path);
}
