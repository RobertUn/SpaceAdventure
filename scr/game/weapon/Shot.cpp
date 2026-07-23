//
// Created by unrob on 11.07.2026.
//

#include <iostream>
#include <cmath>
#include "Shot.h"
#include <SDL3_image/SDL_image.h>

Shot::Shot(SDL_Renderer *renderer, const SDL_FRect& source_position, double degrees,
           const char* file_path, float width, float height, int total_frame, int size_frame,
           float speed, float damage)
    : renderer(renderer), shot_angle(degrees), shot_texture_width(width),
      shot_texture_height(height), total_frame(total_frame), size_frame(size_frame), speed(speed), damage(damage)  {

    init_shot(source_position, file_path);
}

void Shot::init_shot(const SDL_FRect &source_position, const char* file_path) {
    shot_texture = IMG_LoadTexture(renderer, file_path);
    if (!shot_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    shot_position = {
        source_position.x + (source_position.w / 2) - (shot_texture_width / 2),
        source_position.y + (source_position.h / 2) - (shot_texture_height / 2),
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
        sprite_rect.x = static_cast<float>(current_frame * size_frame);
        sprite_rect.y = 0;
        sprite_rect.w = static_cast<float>(size_frame);
        sprite_rect.h = static_cast<float>(size_frame);

        SDL_RenderTextureRotated(renderer, shot_texture, &sprite_rect, &screen_pos, shot_angle, nullptr, SDL_FLIP_NONE);
    }
}


//PLAYER_SHOTS
BasicShot::BasicShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/player/Main ship weapons/Main ship weapon - Projectile - Auto cannon bullet.png",
        96.0f, 96.0f, 4, 32, 1100.0f, 15.0f) {
}

PlasmaShot::PlasmaShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/player/Main ship weapons/Main ship weapon - Projectile - Big Space Gun.png",
        120.0f, 120.0f, 10, 32, 600.0f, 80.0f) {
}

PlayerRocketShot::PlayerRocketShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/player/Main ship weapons/Main ship weapon - Projectile - Rocket.png",
        128.0f, 128.0f, 3, 32, 750.0f, 55.0f) {
}

LaserShot::LaserShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/player/Main ship weapons/Main ship weapon - Projectile - Zapper.png",
        16.0f, 128.0f, 8, 32, 1500.0f, 16.0f) {
}

//ENEMY_SHOTS
BombShot::BombShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Bomb.png",
        64.0f, 64.0f, 16, 16, 900.0f, 25.0f) {
}

RayShot::RayShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Ray.png",
        16.0f, 160.0f, 4, 19, 1750.0f, 15.0f) {
}

EnemyRocketShot::EnemyRocketShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Rocket.png",
        48.0f, 80.0f, 3, 32, 1600.0f, 20.0f) {
}

SpinningBulletShot::SpinningBulletShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Spinning Bullet.png",
        56.0f, 56.0f, 8, 8, 1500.0f, 12.0f) {
}

WaveShot::WaveShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Wave.png",
        128.0f, 48.0f, 6, 64, 750.0f, 18.0f) {
}


//BOSS_SHOTS
BossRocketShot::BossRocketShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Rocket.png",
        144.0f, 240.0f, 3, 32, 900.0f, 60.0f) {
}

BossWaveShot::BossWaveShot(SDL_Renderer* renderer, const SDL_FRect& source_position, double degrees) :
    Shot(renderer, source_position, degrees,
        "../assets/entities/Enemy ship weapons/Wave.png",
        384.0f, 144.0f, 6, 64, 350.0f, 40.0f) {
}
