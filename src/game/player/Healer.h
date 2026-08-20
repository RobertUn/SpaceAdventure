//
// Created by unrob on 18.08.2026.
//

#ifndef SPACE_ADVENTURE_HEALER_H
#define SPACE_ADVENTURE_HEALER_H

#include <string>
#include <array>
#include <SDL3/SDL_rect.h>
#include <SDL3_image/SDL_image.h>

enum class HealerType {
    Health, Shield
};

struct HealerInfo {
    std::string icon_file_path;
    std::string shell_file_path;
};

class Healer {
private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* icon_texture = nullptr;
    SDL_Texture* shell_texture = nullptr;

    HealerType healer_type;
    SDL_FRect healer_position{};
    const float spawn_dist = 150.0f;
    float life_time = 120.0f;
    bool is_healer_dead = false;

    std::array<HealerInfo, 2> healer_texture = {
        HealerInfo{
            "../assets/player/Main Ship/upgrades/healer/health.png",
            "../assets/player/Main Ship/upgrades/shell/health.png"
        },
        HealerInfo{
            "../assets/player/Main Ship/upgrades/healer/shield.png",
            "../assets/player/Main Ship/upgrades/shell/shield.png"
        }
    };

    HealerInfo& get_healer_info(HealerType healer_type);

public:
    Healer(SDL_Renderer* renderer, const SDL_FRect& player_position, HealerType healer_type);
    // Запрещаем копирование
    Healer(const Healer&) = delete;
    Healer& operator=(const Healer&) = delete;

    // Разрешаем перемещение
    Healer(Healer&& other) noexcept;
    Healer& operator=(Healer&& other) noexcept;

    ~Healer();

    void update(float delta_time);
    void draw_healer(float camera_x, float camera_y);

    HealerType get_healer_type() { return healer_type; }
    SDL_FRect get_position() const { return healer_position; }
    float get_texture_radius() const { return ((healer_position.h + healer_position.w ) / 4.0f) * 0.7f; }
    SDL_FPoint get_texture_center() const { return SDL_FPoint{healer_position.x + (healer_position.w / 2.0f), healer_position.y + (healer_position.h / 2.0f)}; }

    bool is_dead() const { return is_healer_dead; }
    void destroy() { is_healer_dead = true; }

};


#endif //SPACE_ADVENTURE_HEALER_H