//
// Created by unrob on 18.08.2026.
//

#include "Healer.h"

#include "upgrades/Upgrade.h"
#include "upgrades/UpgradeDataManager.hpp"

HealerInfo& Healer::get_healer_info(HealerType healer_type) {
    return healer_texture[static_cast<size_t>(healer_type)];
}

Healer::Healer(SDL_Renderer* renderer, const SDL_FRect& player_position, HealerType healer_type) :
                renderer(renderer), healer_type(healer_type) {
    icon_texture = IMG_LoadTexture(renderer, get_healer_info(healer_type).icon_file_path.c_str());
    shell_texture = IMG_LoadTexture(renderer, get_healer_info(healer_type).shell_file_path.c_str());

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> distrib(0.0, 2.0 * M_PI);
    double angle = distrib(gen);

    healer_position = {
        player_position.x + static_cast<float>(std::cos(angle)) * spawn_dist,
        player_position.y + static_cast<float>(std::sin(angle)) * spawn_dist,
        128, 128
    };
}

Healer::Healer(Healer&& other) noexcept : renderer(other.renderer),
        icon_texture(other.icon_texture), shell_texture(other.shell_texture),
        healer_position(other.healer_position), life_time(other.life_time),
        healer_type(other.healer_type), is_healer_dead(other.is_healer_dead) {
    other.icon_texture = nullptr;
    other.shell_texture = nullptr;
}

Healer& Healer::operator=(Healer&& other) noexcept {
    if (this != &other) {
        if (icon_texture) {
            SDL_DestroyTexture(icon_texture);
        }
        if (shell_texture) {
            SDL_DestroyTexture(shell_texture);
        }

        renderer = other.renderer;
        shell_texture = other.shell_texture;
        icon_texture = other.icon_texture;
        healer_position = other.healer_position;
        life_time = other.life_time;
        healer_type = other.healer_type;
        is_healer_dead = other.is_healer_dead;

        other.icon_texture = nullptr;
        other.shell_texture = nullptr;
    }
    return *this;
}

Healer::~Healer() {
    if (icon_texture && shell_texture) {
        SDL_DestroyTexture(icon_texture);
        SDL_DestroyTexture(icon_texture);
    }
}

void Healer::update(float delta_time) {
    life_time = delta_time;
    if (life_time == 0) {
        is_healer_dead = true;
    }
}

void Healer::draw_healer(float camera_x, float camera_y) {
    if (icon_texture && shell_texture) {
        SDL_FRect screen_pos = healer_position;
        screen_pos.x -= camera_x;
        screen_pos.y -= camera_y;

        SDL_RenderTexture(renderer, shell_texture, nullptr, &screen_pos);
        SDL_RenderTexture(renderer, icon_texture, nullptr, &screen_pos);
    }
}
