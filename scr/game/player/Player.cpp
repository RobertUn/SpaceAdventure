//
// Created by unrob on 08.07.2026.
//

#include "Player.h"
#include <cmath>

Player::Player(SDL_Renderer *renderer) : renderer(renderer),
    upgrades_manager(renderer, current_weapon_type, current_engine_type, current_shield_type) {
    attack_interval = WeaponSystem::get_instance().get_interval_by_name(current_weapon_type);

    player_texture = IMG_LoadTexture(
        renderer, "../assets/player/Main Ship/Main Ship - Bases/Main Ship - Base - Full health.png");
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
        player_position.x += move_x * player_speed * delta_time;
        player_position.y += move_y * player_speed * delta_time;
        is_moving = true;
    }

    //attack
    if (attack_timer < attack_interval) {
        attack_timer += delta_time;
    }

    if (SDL_GetMouseState(nullptr, nullptr) && SDL_BUTTON_MASK(SDL_BUTTON_LEFT) && attack_timer >= attack_interval) {
        GameEvent shot_event;
        shot_event.event_type = GameEventType::SPAWN_PLAYER_BULLET;
        shot_event.rect_data = player_position;

        events.push_back(shot_event);
        attack_timer -= attack_interval;
        is_attacking = true;
    }

    //update upgrades
    upgrades_manager.update(delta_time, is_attacking, is_moving);

    is_attacking = false;
    is_moving = false;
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
        player_angle = radians * (180.0f / M_PI) + 90.0;

        SDL_RenderTextureRotated(renderer, player_texture, nullptr, &screen_pos, player_angle, nullptr, SDL_FLIP_NONE);
        upgrades_manager.draw_engine(screen_pos, player_angle);
        upgrades_manager.draw_weapon(screen_pos, player_angle);
    }
}

SDL_FRect Player::get_position() const {
    return player_position;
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

bool Player::is_weapon_unlocked(const WeaponType weapon) {
    return UpgradeDataManager::get_instance().get_upgrade_info(UpgradeType::Weapon, weapon)->is_unlocked;
}

void Player::unlocked_weapon(const WeaponType weapon) {
    if (static_cast<size_t>(weapon) <= 3) {
        UpgradeDataManager::get_instance().update_upgrade_info(UpgradeType::Weapon, weapon, true);
    }
}

void Player::set_current_weapon(const WeaponType new_weapon) {
    current_weapon_type = new_weapon;
    attack_interval = WeaponSystem::get_instance().get_interval_by_name(current_weapon_type);
    upgrades_manager.swap_weapon_upgrade(current_weapon_type);
}