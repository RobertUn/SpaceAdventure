//
// Created by unrob on 08.07.2026.
//

#include "Player.h"
#include <cmath>
#include "../GameAttributes.hpp"

Player::Player(SDL_Renderer *renderer) : renderer(renderer),
                                         upgrades_manager(renderer, current_weapon_type, current_engine_type, current_shield_type) {
    //upgrades_manager.rescale_bonus_attributes(player_bonus_attributes);
    set_current_weapon(current_weapon_type);
    set_current_engine(current_engine_type);
    set_current_shield(current_shield_type);

    player_textures = {
        IMG_LoadTexture(renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Full health.png"),
        IMG_LoadTexture(renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Slight damage.png"),
        IMG_LoadTexture(renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Damaged.png"),
        IMG_LoadTexture(renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Very damaged.png")
    };
    for (SDL_Texture *texture : player_textures) {
        if (!texture) {
            std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
        }
    }
}

Player::~Player() {
    for (SDL_Texture *texture : player_textures) {
        SDL_DestroyTexture(texture);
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
    if (move_x != 0.0f && move_y != 0.0f) {
        move_x *= 0.7071067f;
        move_y *= 0.7071067f;
    }

    if (move_x != 0.0f || move_y != 0.0f) {
        player_position.x += move_x * player_current_attributes.speed * delta_time;
        player_position.y += move_y * player_current_attributes.speed * delta_time;
        is_moving = true;
    }

    //attack
    if (attack_timer < player_current_attributes.attack_interval) {
        attack_timer += delta_time;
    }

    if (SDL_GetMouseState(nullptr, nullptr) && SDL_BUTTON_MASK(SDL_BUTTON_LEFT) && attack_timer >= player_current_attributes.attack_interval) {
        GameEvent shot_event;
        shot_event.event_type = GameEventType::SPAWN_PLAYER_BULLET;
        shot_event.rect_data = player_position;

        events.push_back(shot_event);
        attack_timer -= player_current_attributes.attack_interval;
        is_attacking = true;
    }

    //update upgrades
    upgrades_manager.update(delta_time, is_attacking, is_moving);

    is_attacking = false;
    is_moving = false;

    //texture
    if (player_current_attributes.current_health > 0.0f) {
        float health_ratio = (player_current_attributes.max_health > 0.0f)
           ? std::clamp(player_current_attributes.current_health / player_current_attributes.max_health, 0.0f, 1.0f) : 0.0f;

        size_t health_step = (health_ratio == 0.0f) ? 0 : static_cast<size_t>(std::ceil(health_ratio * 4.0f));
        current_player_texture_index = 4 - health_step;
    }
}

void Player::draw_player(float camera_x, float camera_y) {
    for (SDL_Texture *texture : player_textures) {
        if (texture == nullptr) std::cout << "NULL";
    }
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
    player_angle = radians * (180.0f / M_PI) + 90.0;

    SDL_RenderTextureRotated(renderer, player_textures[current_player_texture_index], nullptr, &screen_pos, player_angle, nullptr, SDL_FLIP_NONE);
    upgrades_manager.draw_upgrades(screen_pos, player_angle);
}

SDL_FRect Player::get_position() const {
    return player_position;
}

SDL_Texture* Player::get_texture() const {
    return player_textures[current_player_texture_index];
}

double Player::get_player_angle() const {
    return player_angle;
}

float Player::get_texture_radius() const {
    return ((player_position.h + player_position.w) / 4.0f) * 0.7f;
}

SDL_FPoint Player::get_texture_center() const {
    return SDL_FPoint{ player_position.x + (player_position.w / 2.0f), player_position.y + (player_position.h / 2.0f) };
}

WeaponType Player::get_current_weapon() const {
    return current_weapon_type;
}

EngineType Player::get_current_engine_type() const {
    return current_engine_type;
}

ShieldType Player::get_current_shield() const {
    return current_shield_type;
}

PlayerCurrentAttributes Player::get_player_attributes() const {
    return player_current_attributes;
}

void Player::take_damage(float damage) {
    if (player_current_attributes.current_health_shield > 0.0f) {
        player_current_attributes.current_health_shield = std::max(0.0f,
            player_current_attributes.current_health_shield -= damage * (1 - player_current_attributes.damage_reduce_coefficient));
    }
    else {
        player_current_attributes.current_health = std::max(0.0f,
            player_current_attributes.current_health -= damage * (1 - player_current_attributes.damage_reduce_coefficient));
    }
}

void Player::take_health(HealerType healer_type) {
    if (healer_type == HealerType::Health &&
        (player_current_attributes.current_health + (player_current_attributes.max_health / 4)) <= player_current_attributes.max_health) {
        player_current_attributes.current_health += (player_current_attributes.max_health / 4);
    }
    if (healer_type == HealerType::Shield &&
        (player_current_attributes.current_health_shield + (player_current_attributes.max_health_shield / 10)) <= player_current_attributes.max_health_shield) {
        player_current_attributes.current_health_shield += (player_current_attributes.max_health_shield / 10);
    }
}

void Player::set_current_weapon(const WeaponType new_weapon) {
    current_weapon_type = new_weapon;
    player_current_attributes.attack_interval = WeaponSystem::get_instance().get_interval_by_name(current_weapon_type) *
        (1 - player_bonus_attributes.attack_interval_bonus);
    upgrades_manager.swap_weapon_upgrade(current_weapon_type);
}

void Player::set_current_engine(const EngineType new_engine) {
    current_engine_type = new_engine;
    upgrades_manager.swap_engine_upgrade(current_engine_type);
    upgrades_manager.rescale_bonus_attributes(player_bonus_attributes);

    auto& global_bonus = GameAttributes::get_instance();
    player_current_attributes.set_to_base();
    player_current_attributes.speed *= ((1 + player_bonus_attributes.speed_bonus) * global_bonus.player_total_speed_bonus);
    player_current_attributes.damage_coefficient = ((1 + player_bonus_attributes.damage_bonus) * global_bonus.player_total_damage_bonus);
    player_current_attributes.max_health_shield *= ((1 + player_bonus_attributes.health_shield_bonus) * global_bonus.player_total_shield_bonus);
    float armor_effective = (1 + player_bonus_attributes.armor_bonus) * global_bonus.player_total_armor_bonus;
    player_current_attributes.damage_reduce_coefficient = 1.0f - (1.0f / armor_effective);
    player_current_attributes.score_coefficient = ((1 + player_bonus_attributes.score_bonus) * global_bonus.player_total_score_bonus);
    player_current_attributes.max_health *= ((1 + player_bonus_attributes.health_bonus) * global_bonus.player_total_health_bonus);
    player_current_attributes.attack_interval = WeaponSystem::get_instance().get_interval_by_name(current_weapon_type) *
        (1 - (player_bonus_attributes.attack_interval_bonus * global_bonus.player_total_attack_interval_bonus));
}

void Player::set_current_shield(const ShieldType new_shield) {
    current_shield_type = new_shield;
    upgrades_manager.swap_shield_upgrade(current_shield_type);
    upgrades_manager.rescale_bonus_attributes(player_bonus_attributes);

    auto& global_bonus = GameAttributes::get_instance();
    player_current_attributes.set_to_base();
    player_current_attributes.speed *= ((1 + player_bonus_attributes.speed_bonus) * global_bonus.player_total_speed_bonus);
    player_current_attributes.damage_coefficient = ((1 + player_bonus_attributes.damage_bonus) * global_bonus.player_total_damage_bonus);
    player_current_attributes.max_health_shield *= ((1 + player_bonus_attributes.health_shield_bonus) * global_bonus.player_total_shield_bonus);
    float armor_effective = (1 + player_bonus_attributes.armor_bonus) * global_bonus.player_total_armor_bonus;
    player_current_attributes.damage_reduce_coefficient = 1.0f - (1.0f / armor_effective);
    player_current_attributes.score_coefficient = ((1 + player_bonus_attributes.score_bonus) * global_bonus.player_total_score_bonus);
    player_current_attributes.max_health *= ((1 + player_bonus_attributes.health_bonus) * global_bonus.player_total_health_bonus);
    player_current_attributes.attack_interval = WeaponSystem::get_instance().get_interval_by_name(current_weapon_type) *
        (1 - (player_bonus_attributes.attack_interval_bonus * global_bonus.player_total_attack_interval_bonus));
}