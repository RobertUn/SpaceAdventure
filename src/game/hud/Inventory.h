//
// Created by unrob on 26.08.2026.
//

#ifndef SPACE_ADVENTURE_INVENTORY_H
#define SPACE_ADVENTURE_INVENTORY_H

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <vector>
#include "../GameEvent.h"
#include "../../Fonts.hpp"
#include <format>

class Inventory {
private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* unlock_shell_texture = nullptr;
    SDL_Texture* lock_shell_texture = nullptr;
    SDL_Texture* current_shell_texture = nullptr;
    SDL_Texture* selected_shell_texture = nullptr;
    SDL_Texture* player_shell_texture = nullptr;

    struct StatTexture {
        SDL_Texture* texture = nullptr;
        SDL_FRect position{};
    };
    std::array<StatTexture, 7> player_statistic{};
    SDL_FRect source_stat_position{};
    float stat_padding = 40.0f;
    bool is_need_rescale = false;
    //ВНИМАНИЕ!!! ЭТОТ МАССИВ СТРОГО ДЛЯ ОТОБРАЖЕНИЯ ИНФЫ,
    //НИКАКОЙ ЛОГИКИ В ИГРЕ ОН НЕ ИМЕЕТ И БОЛЬШЕ НИГДЕ НЕ ИСПОЛЬЗУЕТСЯ
    std::array<float, 5> shot_damage = {15.0f, 15.0f, 80.0f, 55.0f, 6.0f};

    template <typename T>
    struct IconTexture {
        T type{};
        SDL_Texture* texture = nullptr;
        SDL_FRect position{};
        int total_frames{};
        float size_frame{};
        bool selected = false;
    };

    std::array<IconTexture<WeaponType>, 4> weapon_icon_texture = {
        IconTexture<WeaponType>{WeaponType::Basic},
        IconTexture<WeaponType>{WeaponType::Plasma},
        IconTexture<WeaponType>{WeaponType::PlayerRocket},
        IconTexture<WeaponType>{WeaponType::Laser}
    };
    std::array<IconTexture<EngineType>, 4> engine_icon_texture = {
        IconTexture<EngineType>{EngineType::Basic},
        IconTexture<EngineType>{EngineType::Plasma},
        IconTexture<EngineType>{EngineType::Burst},
        IconTexture<EngineType>{EngineType::Supercharged}
    };
    std::array<IconTexture<ShieldType>, 4> shield_icon_texture = {
        IconTexture<ShieldType>{ShieldType::Basic},
        IconTexture<ShieldType>{ShieldType::Sphere},
        IconTexture<ShieldType>{ShieldType::God},
        IconTexture<ShieldType>{ShieldType::Round}
    };

    int window_width;
    int window_height;
    SDL_FRect player_position{};
    float inv_radius = 300.f;
    float player_size = 192.0f;
    float slot_size = 112.0f;
    float padding = 8.0f;
    SDL_FRect inventory_start_position;

    template <typename T, size_t N>
    void calculate_positions(std::array<IconTexture<T>, N>& icons, const std::array<float, N>& angles) {
        float s_c_x = window_width / 2.0f;
        float s_c_y = window_height / 2.0f;

        UpgradeType up_type;
        if constexpr (std::is_same_v<T, EngineType>) {
            up_type = UpgradeType::Engine;
        } else if constexpr (std::is_same_v<T, ShieldType>) {

            up_type = UpgradeType::Shield;
        } else if constexpr (std::is_same_v<T, WeaponType>) {
            up_type = UpgradeType::Weapon;
        } else {
            std::cerr << "Unknown upgrade type" << std::endl;
        }

        for (size_t i = 0; i < icons.size(); i++) {
            float angle_rad = angles[i] * (std::numbers::pi / 180.0f);
            float slot_x = s_c_x + inv_radius * std::cos(angle_rad);
            float slot_y = s_c_y + inv_radius * std::sin(angle_rad);

            icons[i].position = {
                slot_x - (slot_size / 2.0f), slot_y - (slot_size / 2.0f), slot_size, slot_size
            };
            icons[i].texture = IMG_LoadTexture(renderer,
                UpgradeDataManager::get_instance().get_upgrade_info(up_type, icons[i].type)->upgrade_file_path.c_str());
            icons[i].total_frames = UpgradeDataManager::get_instance().get_upgrade_info(up_type, icons[i].type)->total_frames;
            icons[i].size_frame = UpgradeDataManager::get_instance().get_upgrade_info(up_type, icons[i].type)->size_frame;
        }
    }

    void set_stat_info(std::string text, StatTexture& stat, SDL_FRect pos);
    void rescale_statistic(const PlayerCurrentAttributes& player_attributes, WeaponType current_weapon);

    template <typename T, size_t N>
    void update_slot_selection(std::array<IconTexture<T>, N>& icons, const SDL_FPoint& mouse_point) {
        for (auto& slot : icons) {
            slot.selected = SDL_PointInRectFloat(&mouse_point, &slot.position);
        }
    }

    template <typename T, size_t N>
    void draw_slots(const std::array<IconTexture<T>, N>& icons, UpgradeType upgrade_type, T current_player_item) {
        for (const auto& texture : icons) {
            if (texture.selected) {
                SDL_RenderTexture(renderer, selected_shell_texture, nullptr, &texture.position);
            }
            else if (UpgradeDataManager::get_instance().get_upgrade_info(upgrade_type, texture.type)->is_unlocked) {
                if (texture.type == current_player_item) {
                    SDL_RenderTexture(renderer, current_shell_texture, nullptr, &texture.position);
                }
                else {
                    SDL_RenderTexture(renderer, unlock_shell_texture, nullptr, &texture.position);
                }
            }
            else {
                SDL_RenderTexture(renderer, lock_shell_texture, nullptr, &texture.position);
            }
            SDL_FRect sprite_rect = {0, 0, texture.size_frame, texture.size_frame};
            SDL_RenderTexture(renderer, texture.texture, &sprite_rect, &texture.position);
        }
    }

public:
    Inventory(SDL_Renderer *renderer, int window_width, int window_height,
        const PlayerCurrentAttributes& player_attributes, WeaponType current_weapon);
    ~Inventory();

    void update(const PlayerCurrentAttributes& player_attributes, WeaponType current_weapon);
    void handle_event(SDL_Event *application_event, std::vector<GameEvent>& event_queue);
    void draw_inventory(SDL_Texture *player_texture,
        WeaponType current_player_weapon, EngineType current_player_engine, ShieldType current_player_shield);
};


#endif //SPACE_ADVENTURE_INVENTORY_H