//
// Created by unrob on 08.08.2026.
//

#include "Upgrade.h"

Upgrade::Upgrade(SDL_Renderer* renderer, const SDL_FRect& player_position,
    UpgradeType type, SubtypeVariant subtype) : renderer(renderer), upgrade_type(type), upgrade_subtype(subtype) {

    shell_texture = IMG_LoadTexture(renderer, "../assets/player/Main Ship/upgrades/shell/upgrade.png");
    icon_texture = IMG_LoadTexture(renderer, UpgradeDataManager::get_instance().get_upgrade_info(type, subtype)->upgrade_file_path);
    if (!shell_texture || !icon_texture) {
        std::cerr << "SDL texture error: " << SDL_GetError() << std::endl;
    }

    if (upgrade_type == UpgradeType::Shield) {
        icon_sprite_rect.w += 16;
        icon_sprite_rect.h += 16;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> distrib(0.0, 2.0 * M_PI);
    double angle = distrib(gen);

    upgrade_position = {
        player_position.x + static_cast<float>(std::cos(angle)) * spawn_dist,
        player_position.y + static_cast<float>(std::sin(angle)) * spawn_dist,
        128, 128
    };
}

Upgrade::Upgrade(Upgrade&& other) noexcept : renderer(other.renderer),
    shell_texture(other.shell_texture) , icon_texture(other.icon_texture),
    upgrade_type(other.upgrade_type), upgrade_subtype(other.upgrade_subtype),
    upgrade_position(other.upgrade_position), life_time(other.life_time),
    is_upgrade_dead(other.is_upgrade_dead) {
        other.shell_texture = nullptr;
        other.icon_texture = nullptr;
}

Upgrade& Upgrade::operator=(Upgrade&& other) noexcept {
    if (this != &other) {
        if (shell_texture) {
            SDL_DestroyTexture(shell_texture);
            shell_texture = nullptr;
        }
        if (icon_texture) {
            SDL_DestroyTexture(icon_texture);
            icon_texture = nullptr;
        }

        renderer = other.renderer;
        shell_texture = other.shell_texture;
        icon_texture = other.icon_texture;
        upgrade_type = other.upgrade_type;
        upgrade_subtype = other.upgrade_subtype;
        upgrade_position = other.upgrade_position;
        life_time = other.life_time;
        is_upgrade_dead = other.is_upgrade_dead;

        other.shell_texture = nullptr;
        other.icon_texture = nullptr;
    }
    return *this;
}

Upgrade::~Upgrade() {
    if (shell_texture && icon_texture) {
        SDL_DestroyTexture(shell_texture);
        SDL_DestroyTexture(icon_texture);
    }
}

void Upgrade::update(float delta_time) {
    life_time -= delta_time;
    if (life_time <= 0.0) {
        is_upgrade_dead = true;
    }
}

void Upgrade::draw_upgrade(float camera_x, float camera_y) {
    if (shell_texture && icon_texture) {
        SDL_FRect screen_pos = upgrade_position;
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;

        SDL_RenderTexture(renderer, shell_texture, &shell_sprite_rect, &screen_pos);
        SDL_RenderTexture(renderer, icon_texture, &icon_sprite_rect, &screen_pos);
    }
}

void Upgrade::unlock() {
    UpgradeDataManager::get_instance().update_upgrade_info(upgrade_type, upgrade_subtype, true);
}